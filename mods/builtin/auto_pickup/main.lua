-- Auto pickup: on every sixth drop-tick frame, ask the host to collect the
-- first live drop in the configured range.
local mod = ...
mod.on("tick", function(e)
  if e.frame % 6 == 0 then
    game.try_pickup(mod.settings.range)
  end
end)
