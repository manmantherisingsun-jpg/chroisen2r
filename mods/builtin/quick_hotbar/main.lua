-- Quick hotbar: the hotbar page switches at once instead of sliding for 9 frames.
-- The original adds 100 to its page number while the buttons slide, and the skills
-- don't work until it is counted out. The host asks "hotbar_switch_animation" when a
-- slide starts; false lands on the new page right there. The page rule stays in the host.
-- Checks: pnpm mods:check.
local mod = ...
mod.filter("hotbar_switch_animation", function()
  return false
end)
