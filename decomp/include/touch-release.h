#ifndef MATCHING_TOUCH_RELEASE_H
#define MATCHING_TOUCH_RELEASE_H

typedef struct TouchReleaseRectangle {
    short left;
    short top;
    short right;
    short bottom;
    short unk_8;
    short unk_a;
    short unk_c;
    short unk_e;
} TouchReleaseRectangle;

_Static_assert(sizeof(TouchReleaseRectangle) == 16, "touch release rectangle stride");
_Static_assert(__builtin_offsetof(TouchReleaseRectangle, left) == 0, "release left bound");
_Static_assert(__builtin_offsetof(TouchReleaseRectangle, top) == 2, "release top bound");
_Static_assert(__builtin_offsetof(TouchReleaseRectangle, right) == 4, "release right bound");
_Static_assert(__builtin_offsetof(TouchReleaseRectangle, bottom) == 6, "release bottom bound");
_Static_assert(__builtin_offsetof(TouchReleaseRectangle, unk_c) == 12, "release metadata");

extern TouchReleaseRectangle TouchAreaRelease[3];

#endif
