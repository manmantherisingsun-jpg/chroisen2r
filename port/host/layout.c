/* the memory just before gEntity, laid out as in retail. Host code.

   OperateFrameAttibute's summon case (0xd1) indexes gEntity.entities[GetEntityKind(200, i)] without testing
   for -1 (no live summon). It reads entities[-1].kind and, when that equals the summon kind, SetAIState
   and three member stores write entities[-1], the 0x1104 bytes before gEntity. In retail those bytes are
   the tail of ppStr4, which is 800,000 B, defined but never written, so always zero. The read sees 0 and a
   write lands in unused memory. The port's linker places Blend, TouchScreen_scaleX, frame and itemp10 there
   instead. The same exact code then read live pixel data and overwrote itemp10 and Blend.
   The matched source stays as it is: the host defines gEntity behind a zeroed Entity-sized guard.
   The data objects define gEntity as a common symbol (-fcommon), and this definition overrides it.

   Enabled by tools/src/port-build.ts (-DC2R_ENTITY_GUARD=1). ELF only, because the alias uses .set/.type/.size. */
#if defined(C2R_ENTITY_GUARD) && defined(__ELF__)

#define C2R_ENTITY_SIZE 0x1104      /* sizeof(Entity): the same on ARM, i386 and x86_64 */
#define C2R_ENTITY_BANK_SIZE 0x1a964 /* sizeof(EntityBank) = 25 entities */
#define C2R_ENTITY_GUARD_SIZE 0x1120     /* at least one Entity of zeroes, keeping gEntity 32-byte aligned */
#define C2R_STR2(x) #x
#define C2R_STR(x) C2R_STR2(x)

_Static_assert(C2R_ENTITY_BANK_SIZE == 25 * C2R_ENTITY_SIZE, "entity bank size");
_Static_assert(C2R_ENTITY_GUARD_SIZE >= C2R_ENTITY_SIZE && C2R_ENTITY_GUARD_SIZE % 32 == 0, "entity guard");

__attribute__((aligned(32), used)) unsigned char C2R_gEntityStorage[C2R_ENTITY_GUARD_SIZE + C2R_ENTITY_BANK_SIZE];

__asm__(".globl gEntity\n"
        ".type gEntity, %object\n"
        ".size gEntity, " C2R_STR(C2R_ENTITY_BANK_SIZE) "\n"
        ".set gEntity, C2R_gEntityStorage + " C2R_STR(C2R_ENTITY_GUARD_SIZE) "\n");

#else
typedef int c2r_layout_unused; /* ISO C forbids an empty translation unit */
#endif
