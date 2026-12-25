-- Chro drops from monsters: a defeated monster can grant 1 Chro, announced by
-- the host.
local mod = ...
-- Chances are out of 200: 1 regular, 6 named (kind 4..8), 10 boss. Quantity is 1.
-- A player 10 or more levels above the monster drops nothing.
local function chance(e)
  if e.player_level >= e.level + 10 then return 0 end
  if e.boss then return 10 end
  if e.kind >= 4 and e.kind <= 8 then return 6 end
  return 1
end
mod.on("enemy_killed", function(e)
  local roll = chance(e)
  if roll == 0 then return end
  if mod.random() * 200 < roll then
    game.add_chro(1)
    game.message("+1 Chro")
  end
end)
