#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/map-move.h"
#include "../include/file.h"
/* MapMoveToDungeon (0x2b3b0), called by dungeon room transitions. */


extern int gMapMoveCount;

extern int GetDungeonRoomLink(int, int);
extern void FileClose(void), SetDungeonRoomMonster(int, int), UnSetDungeon(void);
extern unsigned GetDungeonMapNum(int);
extern _Bool FileOpen(const char *path, int mode);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
_Static_assert(sizeof(MapMove) == 16, "aligned map move scratch size");
_Static_assert(__builtin_offsetof(MapMove, destination) == 2, "map move map field");
_Static_assert(__builtin_offsetof(MapMove, destinationKind) == 9, "map move direction field");
void MapMoveToDungeon(int x, int y, unsigned direction)
{
  unsigned map;
  MapMove *destination;
  unsigned char *source;
  int records, i;
  int count, selected;
  MapMove row;
  map = GetDungeonMapNum(GetDungeonRoomLink(x, y));
  FileOpen("data/mapmove.dat", 1);
  destination = gMapMove.records;
  records = FilePoint.data[1] + FilePoint.data[2] * 256;
  memset(destination, -1, 150);
  source = FilePoint.data + 3;
  count = 0;
  selected = -1;
  for (i = 0; i < records; i++)
  {
    memcpy(&row, source, 15);
    if (row.destination == map)
    {
      if (row.destinationKind == direction)
      {
        selected = count;
      }
      memcpy(destination + count, &row, 15);
      count++;
    }
    source += 15;
  }

  gMapMoveCount = count;
  FileClose();
  SetDungeonRoomMonster(x, y);
  if (selected != (-1))
  {
    MapMove *entry = destination + selected;
    SetMapMovewithFade(entry->destination, entry->destinationKind, entry->destinationX, entry->destinationY, 5);
  }
  else
  {
    UnSetDungeon();
  }
}
