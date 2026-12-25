-- Streamlined death menu: hide the Recovery Book row when the player owns no
-- books.
-- The rest of the mask and every revival action stay host-owned.
local mod = ...
mod.filter("death_menu_rows", function(mask, book_count)
  if book_count == 0 then
    return mask & ~2
  end
  return mask
end)
