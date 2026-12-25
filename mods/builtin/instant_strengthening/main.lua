-- Instant strengthening: skip the roulette animation and answer the initial
-- Protect Book question from the mod setting.
-- Confirmation and result calculation stay with the original owners.
local mod = ...
mod.filter("strengthen_animation", function()
  return false
end)
mod.filter("strengthen_protection_default", function()
  return mod.settings.protect_book_yes
end)
