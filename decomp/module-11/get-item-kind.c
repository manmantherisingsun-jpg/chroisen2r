/* Local copy of include/options.h with OptionsStorage as a plain struct. */
#define MATCHING_OPTIONS_H
typedef struct OptionsRecord {
    short touchPositions[22][2];
    unsigned char musicVolume;
    unsigned char effectVolume;
    unsigned char gameSpeed;
    unsigned char vibration;
    unsigned char shakeScale;
    unsigned char unk_5d;
    unsigned char unk_5e;
    unsigned char unk_5f;
    unsigned char unk_60[3];
    unsigned char unk_63;
    unsigned char unk_64;
    unsigned char unk_65;
    unsigned char unk_66;
    unsigned char rotatedInput;
    unsigned char unk_68;
    unsigned char unk_69;
    unsigned char padMode;
    unsigned char zoomLevel;
    unsigned char rebirthUnlock;
    unsigned char unk_6d;
    unsigned char unk_6e;
    unsigned char uiSide;
    unsigned char uiLayout;
    unsigned char unk_71;
    unsigned char openSaveSlotMask;
    unsigned char userId[32];
    unsigned char extraBags;
    unsigned char unk_94;
    unsigned char unk_95;
} OptionsRecord;

typedef struct OptionsStorage {
    OptionsRecord record;
} OptionsStorage;

_Static_assert(__builtin_offsetof(OptionsRecord, touchPositions) == 0, "option touchPositions offset");
_Static_assert(__builtin_offsetof(OptionsRecord, musicVolume) == 88, "option unk_58 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, effectVolume) == 89, "option unk_59 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, gameSpeed) == 90, "option unk_5a offset");
_Static_assert(__builtin_offsetof(OptionsRecord, vibration) == 91, "option unk_5b offset");
_Static_assert(__builtin_offsetof(OptionsRecord, shakeScale) == 92, "option unk_5c offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_5d) == 93, "option unk_5d offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_5e) == 94, "option unk_5e offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_5f) == 95, "option unk_5f offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_60) == 96, "option unk_60 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_63) == 99, "option unk_63 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_64) == 100, "option unk_64 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_65) == 101, "option unk_65 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_66) == 102, "option unk_66 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, rotatedInput) == 103, "option rotatedInput offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_68) == 104, "option unk_68 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_69) == 105, "option unk_69 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, padMode) == 106, "option unk_6a offset");
_Static_assert(__builtin_offsetof(OptionsRecord, zoomLevel) == 107, "option unk_6b offset");
_Static_assert(__builtin_offsetof(OptionsRecord, rebirthUnlock) == 108, "option unk_6c offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_6d) == 109, "option unk_6d offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_6e) == 110, "option unk_6e offset");
_Static_assert(__builtin_offsetof(OptionsRecord, uiSide) == 111, "option uiSide offset");
_Static_assert(__builtin_offsetof(OptionsRecord, uiLayout) == 112, "option uiLayout offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_71) == 113, "option unk_71 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, openSaveSlotMask) == 114, "option unk_72 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, userId) == 115, "option unk_73 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, extraBags) == 147, "option extraBags offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_94) == 148, "option unk_94 offset");
_Static_assert(__builtin_offsetof(OptionsRecord, unk_95) == 149, "option unk_95 offset");
_Static_assert(sizeof(OptionsRecord) == 150, "saved option record");
_Static_assert(sizeof(OptionsStorage) == 150, "option allocation");

extern OptionsStorage MyOption __attribute__((aligned(4)));
#include "../include/file.h"
#include "../include/text.h"
#include "../include/player.h"
extern void SetSealedSlotOpen(void),SaveOption(void),FileClose(void);
extern int FileOpenItemKind(int kind);
extern int GetIdleSlotNum(void),GetItCount(),SetItemDataSlot(int),IsExistItem();
extern void SetItCount();
extern int QuestValCheck_GetItem(unsigned kind, unsigned item, int unused);
extern int CanGetItemKind();
extern void FormalMessage2(const char *text, int unused, int color);
extern void CheckSuddenQuest();
typedef struct BundleItem {
    unsigned kind;
    unsigned number;
    unsigned count;
} BundleItem;

/* getItemKind -- materialize equipment, stackable items, or a five-item bundle. */
int getItemKind(int kind,unsigned number,int count)
{
    BundleItem bundle[5];
    unsigned char *data,*entry;
    int entries,offset,i,matched,result,remaining,slot,amount;
    if (kind < 1 || kind > 35) return -1;
    if (kind == 35) {
        if (number == 1) {
            SetSealedSlotOpen();
            SaveOption();
            return -1;
        }
        MyOption.record.extraBags++;
        SaveOption();
    } else {
        if (kind == 34) {
            if (!FileOpenItemKind(kind)) return -1;
            matched = 0;
            data = FilePoint.data;
            entries = (data[1] + data[2] * 256) >> 2;
            offset = entries * 4 + 1;
            for (i = 0; i < entries; i++) {
                if (i) offset += data[i * 4 - 1];
                entry = data + offset;
                if (number == entry[0]) {
                    if (count == matched) {
                        bundle[0].kind = entry[3];
                        bundle[0].number = entry[4];
                        bundle[0].count = entry[5] + entry[6] * 256;
                        bundle[1].kind = entry[7];
                        bundle[1].number = entry[8];
                        bundle[1].count = entry[9] + entry[10] * 256;
                        bundle[2].kind = entry[11];
                        bundle[2].number = entry[12];
                        bundle[2].count = entry[13] + entry[14] * 256;
                        bundle[3].kind = entry[15];
                        bundle[3].number = entry[16];
                        bundle[3].count = entry[17] + entry[18] * 256;
                        bundle[4].kind = entry[19];
                        bundle[4].number = entry[20];
                        bundle[4].count = entry[21] + entry[22] * 256;
                        break;
                    }
                    matched++;
                }
            }
            result = -1;
            /* Retail still consumes the local table if the bundle is absent. */
            for (i = 0; i < 5; i++) {
                if (bundle[i].count) result = getItemKind(bundle[i].kind,bundle[i].number,bundle[i].count);
            }
            FileClose();
            return result;
        }
    }
    if (kind >= 32) {
        if (!CanGetItemKind(kind,number,count)) {
            FormalMessage2(ppStr.rows[333],0,6);
            return -1;
        }
        if (kind == 33) CheckSuddenQuest(2,number,count);
        remaining = count;
        for (slot = 0; slot < 125; slot++) {
            if (Xion.record.bagCapacity[slot / 25] > slot % 25 && IsExistItem(&Xion.record.items[slot]) &&
                Xion.record.items[slot].kind == kind && Xion.record.items[slot].number == number &&
                GetItCount(&Xion.record.items[slot]) < 99) {
                if (GetItCount(&Xion.record.items[slot]) + remaining > 99) {
                    remaining = remaining + GetItCount(&Xion.record.items[slot]) - 99;
                    SetItCount(&Xion.record.items[slot],99);
                } else {
                    SetItCount(&Xion.record.items[slot],GetItCount(&Xion.record.items[slot]) + remaining);
                    QuestValCheck_GetItem(kind,number,count);
                    return slot;
                }
            }
        }
        while (remaining) {
            slot = GetIdleSlotNum();
            Xion.record.items[slot].kind = kind;
            Xion.record.items[slot].number = number;
            amount = remaining;
            if (amount > 99) amount = 99;
            SetItCount(&Xion.record.items[slot],amount);
            if (remaining < 100) remaining = 0;
            else remaining -= 99;
            if (SetItemDataSlot(slot) == -1) {
                Xion.record.items[slot].kind = 0;
                SetItCount(&Xion.record.items[slot],0);
                return -1;
            }
        }
        QuestValCheck_GetItem(kind,number,count);
        return slot;
    }
    slot = GetIdleSlotNum();
    if (slot == -1) {
        FormalMessage2(ppStr.rows[333],0,6);
        FileClose();
        return -1;
    }
    Xion.record.items[slot].number = number;
    Xion.record.items[slot].kind = kind;
    SetItCount(&Xion.record.items[slot],1);
    if (SetItemDataSlot(slot) == -1) {
        Xion.record.items[slot].kind = 0;
        return -1;
    }
    return slot;
}
