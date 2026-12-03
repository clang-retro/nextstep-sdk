/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * The Objective-C run time for static programs. It reads the __OBJC
 * segment of the program (the format of the fragile Objective-C ABI),
 * registers the classes, connects each class to its superclass and its
 * metaclass, adds the categories and makes each selector unique. A
 * selector is a unique string (NXUniqueString).
 *
 * The program loads the run time on the first message or the first call
 * that needs a class, so constructors can send messages.
 */
#include <mach-o/getsect.h>
#include <objc/objc-runtime.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A protocol object, as the compiler makes it. */
struct objc_method_description {
    SEL name;
    char *types;
};
struct objc_method_description_list {
    int count;
    struct objc_method_description list[1];
};
struct objc_protocol {
    Class isa;
    char *protocol_name;
    struct objc_protocol_list *protocol_list;
    struct objc_method_description_list *instance_methods;
    struct objc_method_description_list *class_methods;
};

/* The IMP for a message that no method answers (msg.S). */
extern id _objc_msgForward(id self, SEL sel, ...);
/* The selector forward:: for _objc_msgForward. */
SEL __objc_forward_sel;

/* The class of the constant strings (@"..."). clang puts the address of
 * _NXConstantStringClassReference in the isa of each string, in the
 * section __OBJC,__cstring_object. __objc_load changes it to the class
 * NXConstantString (in libFoundation), if the program has it. */
struct objc_class _NXConstantStringClassReference;
static Class constant_string_class;

static NXHashTable *class_table;
static int loaded;
static int (*class_handler)(const char *name);
static Module *module_list;

/* Return the hash of the name of class data. */
static unsigned
class_hash(const void *info, const void *data)
{
    return NXStrHash(info, ((const struct objc_class *)data)->name);
}

/* Return 1 if classes a and b have the same name. */
static int
class_equal(const void *info, const void *a, const void *b)
{
    (void)info;
    return strcmp(((const struct objc_class *)a)->name, ((const struct objc_class *)b)->name) == 0;
}

static const NXHashTablePrototype class_prototype = {class_hash, class_equal, NXNoEffectFree, 0};

/* Print an error for obj and stop the program. */
static void
default_error(id obj, const char *format, va_list ap)
{
    fprintf(stderr, "objc: ");
    if (obj)
        fprintf(stderr, "%s: ", object_getClassName(obj));
    vfprintf(stderr, format, ap);
    fprintf(stderr, "\n");
    abort();
}

void (*_error)(id obj, const char *format, va_list args) = default_error;

/* Report an error with _error. */
void
__objc_error(id obj, const char *format, ...)
{
    va_list ap;

    va_start(ap, format);
    (*_error)(obj, format, ap);
    va_end(ap);
}

/* Return the unique selector for the name str. */
SEL
sel_registerName(const char *str)
{
    return (SEL)NXUniqueString(str);
}

/* Return the unique selector for the name str (the old name). */
SEL
sel_getUid(const char *str)
{
    return (SEL)NXUniqueString(str);
}

/* Return the name of selector sel. */
const char *
sel_getName(SEL sel)
{
    return sel ? (const char *)sel : "<null selector>";
}

/* Return YES if sel is a unique selector. */
BOOL
sel_isMapped(SEL sel)
{
    return sel && (SEL)NXUniqueString((const char *)sel) == sel;
}

/* Make the method names of list unique selectors. */
static void
map_methods(struct objc_method_list *list)
{
    for (; list; list = list->method_next) {
        int i;
        for (i = 0; i < list->method_count; i++)
            list->method_list[i].method_name =
                (SEL)NXUniqueStringNoCopy((const char *)list->method_list[i].method_name);
    }
}

/* Make the names in a method description list unique selectors. */
static void
map_descriptions(struct objc_method_description_list *list)
{
    int i;

    if (list)
        for (i = 0; i < list->count; i++)
            list->list[i].name = (SEL)NXUniqueStringNoCopy((const char *)list->list[i].name);
}

/* Return the class with the name, or Nil. */
static Class
find_class(const char *name)
{
    struct objc_class key;

    if (!class_table || !name)
        return Nil;
    key.name = name;
    return (Class)NXHashGet(class_table, &key);
}

/* Release the method cache of every class. */
static void
flush_caches(void)
{
    NXHashState state;
    Class cls;

    if (!class_table)
        return;
    state = NXInitHashState(class_table);
    while (NXNextHashState(class_table, &state, (void **)&cls)) {
        free(cls->cache);
        cls->cache = NULL;
        free(cls->isa->cache);
        cls->isa->cache = NULL;
    }
}

/* Register class cls and map the selectors of its methods. */
static void
register_class(Class cls)
{
    if (!class_table)
        class_table = NXCreateHashTable(class_prototype, 64, NULL);
    map_methods(cls->methods);
    map_methods(cls->isa->methods);
    cls->cache = NULL;
    cls->isa->cache = NULL;
    NXHashInsert(class_table, cls);
}

/* Connect class cls to its superclass and to the root metaclass. Before
 * this, super_class and the isa of the metaclass are names. */
static void
connect_class(Class cls)
{
    Class meta = cls->isa;
    Class super, root;

    if (CLS_GETINFO(cls, CLS_MAPPED))
        return;
    CLS_SETINFO(cls, CLS_MAPPED);
    CLS_SETINFO(meta, CLS_MAPPED);
    super = Nil;
    if (cls->super_class) {
        super = find_class((const char *)cls->super_class);
        if (!super)
            __objc_error(nil, "superclass %s of %s is not linked", (const char *)cls->super_class,
                         cls->name);
    }
    root = find_class((const char *)meta->isa);
    if (!root)
        root = cls;
    cls->super_class = super;
    meta->isa = root->isa;
    meta->super_class = super ? super->isa : cls;
}

/* Add category cat to its class. */
static void
add_category(Category cat)
{
    Class cls = find_class(cat->class_name);
    struct objc_method_list *list;

    if (!cls) {
        __objc_error(nil, "class %s of category %s is not linked", cat->class_name,
                     cat->category_name);
        return;
    }
    if ((list = cat->instance_methods) != NULL) {
        map_methods(list);
        list->method_next = cls->methods;
        cls->methods = list;
    }
    if ((list = cat->class_methods) != NULL) {
        map_methods(list);
        list->method_next = cls->isa->methods;
        cls->isa->methods = list;
    }
    if (cat->protocols) {
        cat->protocols->next = cls->protocols;
        cls->protocols = cat->protocols;
    }
}

/* Load the __OBJC segment of the program: the classes, the categories,
 * the selector and class references and the protocols. */
void
__objc_load(void)
{
    Module mods;
    int size = 0, n, i, j;
    SEL *refs;
    char **crefs;
    struct objc_protocol *protos;
    Class protocol_class;

    if (loaded)
        return;
    loaded = 1;
    __objc_forward_sel = sel_registerName("forward::");
    mods = (Module)getsectdata("__OBJC", "__module_info", &size);
    n = mods ? size / (int)sizeof(struct objc_module) : 0;
    module_list = calloc(n + 1, sizeof(Module));
    for (i = 0; i < n; i++) {
        Symtab st = mods[i].symtab;
        module_list[i] = &mods[i];
        if (!st)
            continue;
        for (j = 0; j < st->cls_def_cnt; j++)
            register_class((Class)st->defs[j]);
        for (j = 0; j < (int)st->sel_ref_cnt; j++)
            st->refs[j] = (SEL)NXUniqueStringNoCopy((const char *)st->refs[j]);
    }
    for (i = 0; i < n; i++) {
        Symtab st = mods[i].symtab;
        if (st)
            for (j = 0; j < st->cls_def_cnt; j++)
                connect_class((Class)st->defs[j]);
    }
    for (i = 0; i < n; i++) {
        Symtab st = mods[i].symtab;
        if (st)
            for (j = 0; j < st->cat_def_cnt; j++)
                add_category((Category)st->defs[st->cls_def_cnt + j]);
    }
    refs = (SEL *)getsectdata("__OBJC", "__message_refs", &size);
    for (i = 0; refs && i < size / (int)sizeof(SEL); i++)
        refs[i] = (SEL)NXUniqueStringNoCopy((const char *)refs[i]);
    crefs = (char **)getsectdata("__OBJC", "__cls_refs", &size);
    for (i = 0; crefs && i < size / (int)sizeof(char *); i++) {
        Class c = find_class(crefs[i]);
        if (c)
            crefs[i] = (char *)c;
    }
    constant_string_class = find_class("NXConstantString");
    if (constant_string_class) {
        Class *strs = (Class *)getsectdata("__OBJC", "__cstring_object", &size);
        /* Each constant string is {isa, characters, length}. */
        for (i = 0; strs && i + 2 < size / (int)sizeof(Class); i += 3)
            if (strs[i] == &_NXConstantStringClassReference)
                strs[i] = constant_string_class;
    }
    protocol_class = find_class("Protocol");
    protos = (struct objc_protocol *)getsectdata("__OBJC", "__protocol", &size);
    for (i = 0; protos && i < size / (int)sizeof(*protos); i++) {
        protos[i].isa = protocol_class;
        map_descriptions(protos[i].instance_methods);
        map_descriptions(protos[i].class_methods);
    }
}

/* Find the method for sel in class cls and its superclasses. */
static Method
find_method(Class cls, SEL sel)
{
    for (; cls; cls = cls->super_class) {
        struct objc_method_list *list;
        for (list = cls->methods; list; list = list->method_next) {
            int i;
            for (i = 0; i < list->method_count; i++)
                if (list->method_list[i].method_name == sel)
                    return &list->method_list[i];
        }
    }
    return NULL;
}

/* Put method m in the cache of class cls. */
static void
cache_fill(Class cls, Method m)
{
    Cache c = cls->cache;
    unsigned i;

    if (!c || (c->occupied + 1) * 4 > (c->mask + 1) * 3) {
        unsigned buckets = c ? (c->mask + 1) * 2 : 8;
        Cache n = calloc(1, sizeof(struct objc_cache) + buckets * sizeof(Method));
        if (!n)
            return;
        n->mask = buckets - 1;
        if (c) {
            for (i = 0; i <= c->mask; i++)
                if (c->buckets[i]) {
                    unsigned k = ((unsigned)c->buckets[i]->method_name >> 2) & n->mask;
                    while (n->buckets[k])
                        k = (k + 1) & n->mask;
                    n->buckets[k] = c->buckets[i];
                    n->occupied++;
                }
            free(c);
        }
        cls->cache = c = n;
    }
    i = ((unsigned)m->method_name >> 2) & c->mask;
    while (c->buckets[i])
        i = (i + 1) & c->mask;
    c->buckets[i] = m;
    c->occupied++;
}

/* Send +initialize to the class cls (not a metaclass) and its
 * superclasses, one time each, superclasses first. */
static void
initialize_class(Class cls)
{
    static SEL init_sel;

    if (CLS_GETINFO(cls, CLS_INITIALIZED))
        return;
    CLS_SETINFO(cls, CLS_INITIALIZED);
    CLS_SETINFO(cls->isa, CLS_INITIALIZED);
    if (cls->super_class)
        initialize_class(cls->super_class);
    if (!init_sel)
        init_sel = sel_registerName("initialize");
    if (find_method(cls->isa, init_sel))
        objc_msgSend((id)cls, init_sel);
}

/* Return the IMP for a message sel to an object of class cls. msg.S
 * calls this function. Return the address of _objc_msgForward if no
 * method answers sel. */
long
__objc_msg_lookup(Class cls, SEL sel)
{
    Cache c;
    Method m;

    if (!loaded)
        __objc_load();
    if (cls == &_NXConstantStringClassReference) {
        /* A constant string that the program uses before the run time
         * loads (msg.S read its isa before __objc_load). */
        if (!constant_string_class)
            __objc_error(nil, "the program has no class NXConstantString (link with "
                              "-lFoundation)");
        cls = constant_string_class;
    }
    if (!CLS_GETINFO(cls, CLS_INITIALIZED)) {
        Class target = ISMETA(cls) ? find_class(cls->name) : cls;
        if (target)
            initialize_class(target);
    }
    c = cls->cache;
    if (c) {
        unsigned i = ((unsigned)sel >> 2) & c->mask;
        while (c->buckets[i]) {
            if (c->buckets[i]->method_name == sel)
                return (long)c->buckets[i]->method_imp;
            i = (i + 1) & c->mask;
        }
    }
    m = find_method(cls, sel);
    if (m) {
        cache_fill(cls, m);
        return (long)m->method_imp;
    }
    if (sel == __objc_forward_sel || !find_method(cls, __objc_forward_sel))
        __objc_error(nil, "%s does not recognize selector %s", cls->name, sel_getName(sel));
    return (long)_objc_msgForward;
}

/* Return the class with the name. If it is not linked, call the class
 * handler (if one is set) and try again. Return nil if it is not found. */
id
objc_getClass(const char *name)
{
    Class cls;

    if (!loaded)
        __objc_load();
    cls = find_class(name);
    if (!cls && class_handler && class_handler(name))
        cls = find_class(name);
    return (id)cls;
}

/* Return the class with the name, or nil. Do not call the class handler. */
id
objc_lookUpClass(const char *name)
{
    if (!loaded)
        __objc_load();
    return (id)find_class(name);
}

/* Return the metaclass of the class with the name, or nil. */
id
objc_getMetaClass(const char *name)
{
    Class cls = (Class)objc_getClass(name);

    return cls ? (id)cls->isa : nil;
}

/* Add class cls (with its metaclass) that the program made at run time. */
void
objc_addClass(Class cls)
{
    if (!loaded)
        __objc_load();
    register_class(cls);
    connect_class(cls);
}

/* Return the table of all classes. */
NXHashTable *
objc_getClasses(void)
{
    if (!loaded)
        __objc_load();
    return class_table;
}

/* Return the modules of the program, in a list that ends with NULL. */
Module *
objc_getModules(void)
{
    if (!loaded)
        __objc_load();
    return module_list;
}

/* Load modules from object files at run time. A static program cannot do
 * this. Return 1 (an error). */
int
objc_loadModules(char *files[], NXStream *stream, void (*callback)(Class, Category),
                 struct mach_header **header, char *debug_file)
{
    (void)files;
    (void)stream;
    (void)callback;
    (void)header;
    (void)debug_file;
    return 1;
}

/* Unload modules. A static program has no loaded modules. Return -1. */
long
objc_unloadModules(NXStream *stream, void (*callback)(Class, Category))
{
    (void)stream;
    (void)callback;
    return -1;
}

/* Set the function that objc_getClass calls for a class that is not
 * linked. The function returns nonzero if it made the class. */
void
objc_setClassHandler(int (*handler)(const char *))
{
    class_handler = handler;
}

/* Tell the run time that the program has more than one thread. The run
 * time does not lock, so this has no effect. */
void
objc_setMultithreaded(BOOL flag)
{
    (void)flag;
}

/* Return the method of class cls (and its superclasses) for sel. */
Method
class_getInstanceMethod(Class cls, SEL sel)
{
    if (!loaded)
        __objc_load();
    return cls ? find_method(cls, sel) : NULL;
}

/* Return the class method of class cls for sel. */
Method
class_getClassMethod(Class cls, SEL sel)
{
    if (!loaded)
        __objc_load();
    return cls ? find_method(GETMETA(cls), sel) : NULL;
}

/* Add the methods of list to class cls. */
void
class_addMethods(Class cls, struct objc_method_list *list)
{
    map_methods(list);
    list->method_next = cls->methods;
    cls->methods = list;
    flush_caches();
}

/* Remove the methods of list from class cls. */
void
class_removeMethods(Class cls, struct objc_method_list *list)
{
    struct objc_method_list **pp;

    for (pp = &cls->methods; *pp; pp = &(*pp)->method_next)
        if (*pp == list) {
            *pp = list->method_next;
            break;
        }
    flush_caches();
}

/* Return the instance variable of class cls (or a superclass) with the
 * name, or NULL. */
Ivar
class_getInstanceVariable(Class cls, const char *name)
{
    for (; cls; cls = cls->super_class)
        if (cls->ivars) {
            int i;
            for (i = 0; i < cls->ivars->ivar_count; i++)
                if (strcmp(cls->ivars->ivar_list[i].ivar_name, name) == 0)
                    return &cls->ivars->ivar_list[i];
        }
    return NULL;
}

/* Let class imposter take the place of class original: the name of
 * original then gives imposter. imposter must be a subclass of original
 * with no new instance variables. Return imposter. */
Class
class_poseAs(Class imposter, Class original)
{
    char *name;
    char **crefs;
    int size = 0, i;

    if (!loaded)
        __objc_load();
    if (imposter->instance_size != original->instance_size) {
        __objc_error((id)imposter, "cannot pose as %s: instance variables were added",
                     original->name);
        return Nil;
    }
    NXHashRemove(class_table, original);
    name = malloc(strlen(original->name) + 2);
    if (name) {
        name[0] = '_';
        strcpy(name + 1, original->name);
        NXHashRemove(class_table, imposter);
        imposter->name = original->name;
        imposter->isa->name = original->name;
        original->name = name;
        original->isa->name = name;
        NXHashInsert(class_table, original);
        NXHashInsert(class_table, imposter);
    }
    CLS_SETINFO(imposter, CLS_POSING);
    crefs = (char **)getsectdata("__OBJC", "__cls_refs", &size);
    for (i = 0; crefs && i < size / (int)sizeof(char *); i++)
        if (crefs[i] == (char *)original)
            crefs[i] = (char *)imposter;
    flush_caches();
    return imposter;
}

/* Return the version of class cls. */
int
class_getVersion(Class cls)
{
    return (int)cls->version;
}

/* Set the version of class cls. */
void
class_setVersion(Class cls, int version)
{
    cls->version = version;
}

/* Skip one type in a type encoding. Return a pointer after it. */
static const char *
skip_type(const char *t)
{
    while (*t && strchr("rnNoORV", *t))
        t++;
    switch (*t) {
    case '\0':
        return t;
    case '^':
        return skip_type(t + 1);
    case '[': {
        t++;
        while (*t >= '0' && *t <= '9')
            t++;
        t = skip_type(t);
        return *t == ']' ? t + 1 : t;
    }
    case '{':
    case '(': {
        char close = *t == '{' ? '}' : ')';
        int depth = 1;
        t++;
        while (*t && depth) {
            if (*t == '{' || *t == '(')
                depth++;
            else if (*t == '}' || *t == ')')
                depth--;
            t++;
        }
        (void)close;
        return t;
    }
    case 'b':
        t++;
        while (*t >= '0' && *t <= '9')
            t++;
        return t;
    default:
        return t + 1;
    }
}

/* Skip the offset after a type (digits, with an optional sign). */
static const char *
skip_offset(const char *t, int *offset)
{
    int sign = 1, v = 0;

    if (*t == '+' || *t == '-') {
        sign = *t == '-' ? -1 : 1;
        t++;
    }
    while (*t >= '0' && *t <= '9')
        v = v * 10 + (*t++ - '0');
    if (offset)
        *offset = sign * v;
    return t;
}

/* Return the number of arguments of method m, with self and _cmd. */
unsigned
method_getNumberOfArguments(Method m)
{
    const char *t = m->method_types;
    unsigned n = 0;

    t = skip_offset(skip_type(t), NULL);
    while (*t) {
        t = skip_offset(skip_type(t), NULL);
        n++;
    }
    return n;
}

/* Return the size of the arguments of method m in bytes. */
unsigned
method_getSizeOfArguments(Method m)
{
    int size = 0;

    skip_offset(skip_type(m->method_types), &size);
    return (unsigned)size;
}

/* Give the type and the offset of argument arg (0 is self) of method m.
 * Return the number of arguments. */
unsigned
method_getArgumentInfo(Method m, int arg, const char **type, int *offset)
{
    const char *t = skip_offset(skip_type(m->method_types), NULL);
    int n = 0;

    *type = NULL;
    *offset = 0;
    while (*t) {
        const char *start = t;
        int off;
        t = skip_offset(skip_type(t), &off);
        if (n == arg) {
            *type = start;
            *offset = off;
        }
        n++;
    }
    return (unsigned)n;
}

/* Load the classes before main. The class references in the program are
 * names until the run time loads them. */
__attribute__((constructor)) static void
objc_load_constructor(void)
{
    __objc_load();
}
