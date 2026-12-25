#ifndef MATCHING_COMBAT_FEEDBACK_H
#define MATCHING_COMBAT_FEEDBACK_H

/* Floating damage and recovery numbers: SetAniDigit queues one, OperateAniDigit ages it and
   DrawAniDigit draws it (20 slots, retail AniDigit is 320 B). */
struct AniDigit {
    int number;
    unsigned short age;
    unsigned short x;
    unsigned short y;
    unsigned short kind;
    unsigned char flag;
    unsigned char unknown_000d[3];
};

_Static_assert(sizeof(struct AniDigit) == 16, "animated digit stride");
_Static_assert(__builtin_offsetof(struct AniDigit, flag) == 12, "animated digit flag");

extern struct AniDigit AniDigit[20];

/* Hit sparks: SetAttackedEffect queues one at a signed x/y position pair,
   OperateAttackecEffect ages it and DrawAttackecEffect draws it (10 slots, 60 B). */
typedef struct HitEffect {
    short xy[2];
    signed char age;
    unsigned char kind;
} HitEffect;

_Static_assert(sizeof(HitEffect) == 6, "hit effect stride");
_Static_assert(__builtin_offsetof(HitEffect, age) == 4, "hit effect age");

extern HitEffect atteff[10];

#endif
