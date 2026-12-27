local mod = ...
mod.data.changes = 0
mod.on("map_changed", function()
  mod.data.changes = mod.data.changes + 1
  print(mod.id, mod.data.changes)
end)
