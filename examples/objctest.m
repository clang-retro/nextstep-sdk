/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Checks the Objective-C run time of libsys: classes, inheritance,
 * messages to super, class methods, +initialize, categories, protocols,
 * forwarding, structure and floating-point results, the run-time
 * functions, the classes List, Storage, HashTable and NXStringTable, and
 * the typed streams, StreamTable, NXBundle and the localized strings. Prints one line per
 * failure and a summary.
 */
#pragma clang diagnostic ignored "-Wdeprecated-objc-isa-usage"
#include <objc/HashTable.h>
#include <objc/List.h>
#include <objc/NXBundle.h>
#include <objc/NXStringTable.h>
#include <objc/Protocol.h>
#include <objc/Storage.h>
#include <objc/StreamTable.h>
#include <objc/error.h>
#include <objc/typedstream.h>
#include <stdio.h>
#include <streams/streams.h>
#include <string.h>

static int failures, checks;
#define CHECK(c)                                                                                   \
    do {                                                                                           \
        ++checks;                                                                                  \
        if (!(c)) {                                                                                \
            ++failures;                                                                            \
            printf("FAIL line %d: %s\n", __LINE__, #c);                                            \
        }                                                                                          \
    } while (0)

struct point {
    int x, y, z;
};

@protocol Shape
- (int)area;
@end

@interface Square : Object <Shape> {
    int side;
}
+ (int)count;
- initSide:(int)s;
- (int)side;
- (int)area;
- (struct point)corner;
- (double)half;
@end

static int squares, initialized;

@implementation Square
/* Counts the calls of +initialize. */
+ initialize
{
    initialized++;
    return self;
}

/* Returns the number of squares made. */
+ (int)count
{
    return squares;
}

/* Initializes a square with side s. */
- initSide:(int)s
{
    [super init];
    side = s;
    squares++;
    return self;
}

/* Returns the side. */
- (int)side
{
    return side;
}

/* Returns the area. */
- (int)area
{
    return side * side;
}

/* Returns a structure. */
- (struct point)corner
{
    struct point p = {side, side * 2, side * 3};
    return p;
}

/* Returns a double. */
- (double)half
{
    return side / 2.0;
}

/* Writes the side to a typed stream. */
- write:(NXTypedStream *)stream
{
    [super write:stream];
    NXWriteTypes(stream, "i", &side);
    return self;
}

/* Reads the side from a typed stream. */
- read:(NXTypedStream *)stream
{
    [super read:stream];
    NXReadTypes(stream, "i", &side);
    return self;
}
@end

@interface Cube : Square
- (int)area;
- (int)volume;
@end

@implementation Cube
/* Returns the area of the six faces: uses the area of Square. */
- (int)area
{
    return 6 * [super area];
}

/* Returns the volume. */
- (int)volume
{
    return [self side] * [super area];
}
@end

@interface Square (Perimeter)
- (int)perimeter;
@end

@implementation Square (Perimeter)
/* Returns the perimeter (a method from a category). */
- (int)perimeter
{
    return 4 * side;
}
@end

@interface Proxy : Object {
  @public
    id target;
    SEL last;
}
@end

@implementation Proxy
/* Sends each unknown message to the target. */
- forward:(SEL)sel :(marg_list)args
{
    last = sel;
    return [target performv:sel:args];
}
@end

@interface Object (Unknown)
- (int)side;
- (int)perimeter;
@end

/* Checks List, Storage, HashTable and NXStringTable. */
static void
check_collections(void)
{
    List *l = [[List alloc] init], *l2;
    Storage *st = [[Storage alloc] initCount:0
                                 elementSize:sizeof(struct point)
                                 description:"{iii}"];
    HashTable *h = [[HashTable alloc] initKeyDesc:"*" valueDesc:"i"];
    NXStringTable *t = [[NXStringTable alloc] init], *t2;
    id a = [Object new], b = [Object new], c = [Object new];
    struct point pt = {1, 2, 3};
    NXHashState hs;
    const void *k;
    void *v;
    NXStream *s;
    char key[16];
    int i, n, sum;

    [l addObject:a];
    [l addObject:c];
    [l insertObject:b at:1];
    CHECK([l count] == 3 && [l objectAt:1] == b && [l lastObject] == c);
    CHECK([l indexOf:c] == 2 && [l indexOf:l] == NX_NOT_IN_LIST);
    CHECK([l addObject:nil] == nil && [l count] == 3);
    [l addObjectIfAbsent:a];
    CHECK([l count] == 3);
    l2 = [l copy];
    CHECK([l2 isEqual:l] && l2->dataPtr != l->dataPtr);
    CHECK([l removeObject:b] == b && [l count] == 2 && [l objectAt:1] == c);
    CHECK(![l2 isEqual:l]);
    CHECK([l replaceObjectAt:0 with:b] == a && [l objectAt:0] == b);
    CHECK([l removeLastObject] == c && [l count] == 1);
    for (i = 0; i < 40; i++)
        [l addObject:a];
    CHECK([l count] == 41 && [l capacity] >= 41);
    [[l empty] free];
    [l2 free];

    [st addElement:&pt];
    pt.x = 7;
    [st insertElement:&pt at:0];
    CHECK([st count] == 2 && ((struct point *)[st elementAt:0])->x == 7);
    CHECK(((struct point *)[st elementAt:1])->z == 3 && [st elementAt:2] == NULL);
    CHECK(strcmp([st description], "{iii}") == 0);
    [st setNumSlots:5];
    CHECK([st count] == 5 && ((struct point *)[st elementAt:4])->y == 0);
    [st removeElementAt:0];
    CHECK([st count] == 4 && ((struct point *)[st elementAt:0])->x == 1);
    [st free];

    for (i = 0; i < 100; i++) {
        snprintf(key, sizeof(key), "k%d", i);
        [h insertKey:NXUniqueString(key) value:(void *)(long)i];
    }
    CHECK([h count] == 100);
    CHECK((long)[h valueForKey:"k42"] == 42 && [h isKey:"k99"] && ![h isKey:"k100"]);
    CHECK((long)[h insertKey:"k42" value:(void *)7L] == 42 && (long)[h valueForKey:"k42"] == 7);
    CHECK((long)[h removeKey:"k7"] == 7 && [h count] == 99 && ![h isKey:"k7"]);
    hs = [h initState];
    n = sum = 0;
    while ([h nextState:&hs key:&k value:&v]) {
        n++;
        sum += (int)(long)v;
    }
    CHECK(n == 99 && sum == 4950 - 7 - 42 + 7);
    [h free];

    s = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXPrintf(s,
             "/* strings */ \"hello\" = \"Hello, World\\n\";\n\"quote \\\"x\\\"\"; \"a\"=\"b\";");
    NXSeek(s, 0, NX_FROMSTART);
    CHECK([t readFromStream:s] == t);
    NXCloseMemory(s, NX_FREEBUFFER);
    CHECK([t count] == 3);
    CHECK(strcmp([t valueForStringKey:"hello"], "Hello, World\n") == 0);
    CHECK(strcmp([t valueForStringKey:"quote \"x\""], "quote \"x\"") == 0);
    CHECK(strcmp([t valueForStringKey:"a"], "b") == 0);
    [t insertKey:"a" value:"c"];
    CHECK([t count] == 3 && strcmp([t valueForStringKey:"a"], "c") == 0);
    s = NXOpenMemory(NULL, 0, NX_READWRITE);
    [t writeToStream:s];
    NXSeek(s, 0, NX_FROMSTART);
    t2 = [[NXStringTable alloc] init];
    CHECK([t2 readFromStream:s] == t2 && [t2 count] == 3);
    CHECK(strcmp([t2 valueForStringKey:"hello"], "Hello, World\n") == 0);
    NXCloseMemory(s, NX_FREEBUFFER);
    s = NXOpenMemory(NULL, 0, NX_READWRITE);
    NXPrintf(s, "\"bad\" = ;");
    NXSeek(s, 0, NX_FROMSTART);
    CHECK([t2 readFromStream:s] == nil);
    NXCloseMemory(s, NX_FREEBUFFER);
    [t free];
    [t2 free];
    [a free];
    [b free];
    [c free];
}

@interface Node : Object
{
@public
    id next, back;
    double weight;
    struct point pos;
    char *label;
    SEL action;
}
@end

@implementation Node
/* Writes the node: next always, back only as a reference. */
- write:(NXTypedStream *)stream
{
    [super write:stream];
    NXWriteTypes(stream, "@d{point=iii}*:", &next, &weight, &pos, &label, &action);
    NXWriteObjectReference(stream, back);
    return self;
}

/* Reads the node. */
- read:(NXTypedStream *)stream
{
    [super read:stream];
    NXReadTypes(stream, "@d{point=iii}*:", &next, &weight, &pos, &label, &action);
    back = NXReadObject(stream);
    return self;
}
@end

/* Checks the typed streams. */
static void
check_typedstreams(void)
{
    static const unsigned char be_header[] = {4, 11, 't', 'y', 'p', 'e', 'd', 's', 't', 'r', 'e',
                                              'a', 'm', 0x81, 0x03, 0xa2};
    static const unsigned char le_header[] = {4, 11, 's', 't', 'r', 'e', 'a', 'm', 't', 'y', 'p',
                                              'e', 'd', 0x81, 0xa2, 0x03};
    NXStream *m;
    NXTypedStream *ts;
    char *buf, *addr;
    int len, max, i = 300, j = -5, k;
    const short one = 1;
    short sh;
    float f = 2.5f;
    double d;
    List *l = [[List alloc] init], *l2;
    Storage *st = [[Storage alloc] initCount:2 elementSize:sizeof(int) description:"i"], *st2;
    HashTable *h = [[HashTable alloc] initKeyDesc:"%" valueDesc:"i"], *h2;
    Node *a = [Node new], *b = [Node new], *c = [Node new], *r;
    Square *sq;

    /* The bytes of a stream: the header, the type string "i" and 300. */
    m = NXOpenMemory(NULL, 0, NX_READWRITE);
    ts = NXOpenTypedStream(m, NX_WRITEONLY);
    NXWriteTypes(ts, "i", &i);
    NXCloseTypedStream(ts);
    NXGetMemoryBuffer(m, &addr, &len, &max);
    CHECK(len == 16 + 3 + 3);
    CHECK(memcmp(addr, *(const unsigned char *)&one ? le_header : be_header, 16) == 0);
    CHECK((unsigned char)addr[16] == 0x84 && addr[17] == 1 && addr[18] == 'i');
    CHECK((unsigned char)addr[19] == 0x81);
    NXSeek(m, 0, NX_FROMSTART);
    ts = NXOpenTypedStream(m, NX_READONLY);
    CHECK(ts != NULL && NXSystemVersion(ts) == NXSYSTEMVERSION && !NXTypedStreamIsSwapped(ts));
    NXReadTypes(ts, "i", &k);
    CHECK(k == 300 && NXEndOfTypedStream(ts));
    NXCloseTypedStream(ts);
    NXCloseMemory(m, NX_FREEBUFFER);

    /* Values of many types, and objects with references. */
    [[st replaceElementAt:0 with:&i] replaceElementAt:1 with:&j];
    [h insertKey:"one" value:(void *)1];
    [h insertKey:"two" value:(void *)2];
    a->next = b;
    b->next = c;
    c->next = nil;
    c->back = b;
    b->back = a;
    a->back = [Node new]; /* not written: only a reference */
    a->weight = 0.25;
    b->weight = -7;
    a->pos.x = 1;
    a->pos.y = 70000;
    a->pos.z = -3;
    a->label = "first";
    b->label = "first";
    a->action = @selector(area);
    [l addObject:a];
    [l addObject:[[Square alloc] initSide:5]];
    [l addObject:st];
    [l addObject:h];
    [l addObject:a];
    m = NXOpenMemory(NULL, 0, NX_READWRITE);
    ts = NXOpenTypedStream(m, NX_WRITEONLY);
    sh = -2;
    NXWriteTypes(ts, "sfc", &sh, &f, "x");
    NXWriteRootObject(ts, l);
    NXCloseTypedStream(ts);
    NXSeek(m, 0, NX_FROMSTART);
    ts = NXOpenTypedStream(m, NX_READONLY);
    CHECK(ts != NULL);
    {
        char ch = 0;

        NXReadTypes(ts, "sfc", &sh, &f, &ch);
        CHECK(sh == -2 && f == 2.5f && ch == 'x');
    }
    l2 = NXReadObject(ts);
    CHECK(NXTypedStreamClassVersion(ts, "List") == 0);
    CHECK(NXTypedStreamClassVersion(ts, "Nothing") == -1);
    NXCloseTypedStream(ts);
    NXCloseMemory(m, NX_FREEBUFFER);
    CHECK([l2 isKindOf:[List class]] && [l2 count] == 5);
    r = [l2 objectAt:0];
    CHECK([r isMemberOf:[Node class]] && r != a && [l2 objectAt:4] == r);
    CHECK(r->weight == 0.25 && r->pos.y == 70000 && r->pos.z == -3);
    CHECK(strcmp(r->label, "first") == 0 && r->action == @selector(area));
    CHECK(r->back == nil);
    CHECK(((Node *)r->next)->weight == -7 && ((Node *)r->next)->back == r);
    CHECK(((Node *)((Node *)r->next)->next)->back == r->next);
    sq = [l2 objectAt:1];
    CHECK([sq isMemberOf:[Square class]] && [sq side] == 5);
    st2 = [l2 objectAt:2];
    CHECK([st2 count] == 2 && *(int *)[st2 elementAt:0] == 300 && *(int *)[st2 elementAt:1] == -5);
    h2 = [l2 objectAt:3];
    CHECK([h2 count] == 2 && (long)[h2 valueForKey:NXUniqueString("two")] == 2);

    /* A buffer. */
    buf = NXWriteRootObjectToBuffer(sq, &len);
    CHECK(buf != NULL && len > 16);
    r = NXReadObjectFromBuffer(buf, len);
    CHECK([r isMemberOf:[Square class]] && [(Square *)r side] == 5);
    NXFreeObjectBuffer(buf, len);

    /* A wrong type and a bad header raise an error or return NULL. */
    m = NXOpenMemory(NULL, 0, NX_READWRITE);
    ts = NXOpenTypedStream(m, NX_WRITEONLY);
    NXWriteTypes(ts, "i", &i);
    NXCloseTypedStream(ts);
    NXSeek(m, 0, NX_FROMSTART);
    ts = NXOpenTypedStream(m, NX_READONLY);
    {
        volatile int code = 0;

        NX_DURING
            NXReadTypes(ts, "d", &d);
        NX_HANDLER
            code = NXLocalHandler.code;
        NX_ENDHANDLER
        CHECK(code == TYPEDSTREAM_TYPE_DESCRIPTOR_ERROR);
    }
    NXCloseTypedStream(ts);
    NXCloseMemory(m, NX_FREEBUFFER);
    m = NXOpenMemory("not a typed stream", 18, NX_READONLY);
    CHECK(NXOpenTypedStream(m, NX_READONLY) == NULL);
    NXCloseMemory(m, NX_SAVEBUFFER);
}

extern int NXArgc;
extern char **NXArgv;

/* Checks StreamTable, NXBundle, the localized strings and NXArgv. */
static void
check_bundles(void)
{
    StreamTable *st = [[StreamTable alloc] initKeyDesc:"*"];
    NXStringTable *t = [[NXStringTable alloc] init];
    NXBundle *b = [NXBundle mainBundle];
    Square *sq = [[Square alloc] initSide:4], *got;
    char path[1024];
    const void *k;
    id v;
    NXHashState hs;

    CHECK(NXArgc >= 1 && NXArgv != NULL && strstr(NXArgv[0], "objctest") != NULL);

    [st insertStreamKey:"sq" value:sq];
    got = [st valueForStreamKey:"sq"];
    CHECK(got != sq && [got isMemberOf:[Square class]] && [got side] == 4);
    CHECK([st valueForStreamKey:"none"] == nil);
    hs = [st initStreamState];
    CHECK([st nextStreamState:&hs key:&k value:&v] && strcmp(k, "sq") == 0 && [v side] == 4);
    got = [st removeStreamKey:"sq"];
    CHECK([got side] == 4 && [st count] == 0);
    [st free];

    CHECK(b != nil && b == [NXBundle bundleForClass:[Square class]]);
    CHECK(strcmp([b directory], ".") == 0);
    CHECK([b classNamed:"Cube"] == [Cube class]);
    [t insertKey:"Hello" value:"Bonjour"];
    CHECK([t writeToFile:"./Localizable.strings"] == t);
    CHECK([b getPath:path forResource:"Localizable" ofType:"strings"]);
    CHECK(strcmp(path, "./Localizable.strings") == 0);
    CHECK(![b getPath:path forResource:"Missing" ofType:"strings"]);
    CHECK(strcmp(NXLocalizedString("Hello", NULL, "greeting"), "Bonjour") == 0);
    CHECK(strcmp(NXLocalizedString("Bye", "Au revoir", NULL), "Au revoir") == 0);
    CHECK(strcmp(NXLocalString("Bye", NULL, NULL), "Bye") == 0);
    [t free];
}

/* Runs the checks and prints the summary. */
int
main(void)
{
    Square *s = [[Square alloc] initSide:3];
    Cube *c = [[Cube alloc] initSide:2];
    Proxy *p = [Proxy new];
    struct point pt;
    id nothing = nil;

    CHECK(s != nil && c != nil);
    CHECK(initialized == 2); /* Square, then Cube (Square again via super) */
    CHECK([s side] == 3);
    CHECK([s area] == 9);
    CHECK([c area] == 24);
    CHECK([c volume] == 8);
    CHECK([Square count] == 2);
    CHECK([s perimeter] == 12);
    CHECK([c perimeter] == 8);
    pt = [s corner];
    CHECK(pt.x == 3 && pt.y == 6 && pt.z == 9);
    CHECK([s half] == 1.5);
    CHECK([nothing side] == 0);

    CHECK([s isKindOf:[Square class]]);
    CHECK([c isKindOf:[Square class]]);
    CHECK(![s isKindOf:[Cube class]]);
    CHECK([c isMemberOf:[Cube class]]);
    CHECK([c isKindOfClassNamed:"Object"]);
    CHECK(strcmp([c name], "Cube") == 0);
    CHECK(strcmp([Cube name], "Cube") == 0);
    CHECK([c superclass] == [Square class]);
    CHECK([s respondsTo:@selector(perimeter)]);
    CHECK(![s respondsTo:@selector(volume)]);
    CHECK([Cube instancesRespondTo:@selector(volume)]);
    CHECK([s conformsTo:@protocol(Shape)]);
    CHECK([c conformsTo:@protocol(Shape)]);
    CHECK(![p conformsTo:@protocol(Shape)]);
    CHECK(strcmp([@protocol(Shape) name], "Shape") == 0);
    CHECK([@protocol(Shape) descriptionForInstanceMethod:@selector(area)] != NULL);
    CHECK((int)(long)[s perform:@selector(side)] == 3);

    CHECK(objc_getClass("Cube") == [Cube class]);
    CHECK(objc_getClass("NoSuchClass") == nil);
    CHECK(sel_getUid("area") == @selector(area));
    CHECK(strcmp(sel_getName(@selector(initSide:)), "initSide:") == 0);
    CHECK(class_getInstanceMethod([Cube class], @selector(perimeter)) != NULL);
    CHECK(method_getNumberOfArguments(
              class_getInstanceMethod([Square class], @selector(initSide:))) == 3);
    CHECK(class_getInstanceVariable([Cube class], "side") != NULL);

    p->target = s;
    CHECK([(id)p side] == 3);
    CHECK(p->last == @selector(side));
    CHECK([(id)p perimeter] == 12);

    [c free];
    [s free];
    [p free];
    check_collections();
    check_typedstreams();
    check_bundles();
    printf("objctest: %d of %d checks passed\n", checks - failures, checks);
    return failures != 0;
}
