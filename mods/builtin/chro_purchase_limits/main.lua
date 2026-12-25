-- Per-save purchase limits: cap four Chro shop rows per save and count each
-- accepted purchase.
-- Counts live in mod.data, so they
-- persist per save slot under moddata/ and never in a character save; the host
-- still owns the purchase transaction and its wallet.
local mod = ...
-- tab, row, max. Same rows as the original purchase-limit table.
local limits = { ["2:3"] = 4, ["2:8"] = 10, ["2:9"] = 10, ["2:11"] = 4 }
local function key(tab, row)
  return string.format("%d:%d", tab, row)
end
mod.filter("shop_can_buy", function(item_id, tab, row)
  local max = limits[key(tab, row)]
  if not max then return true end
  local count = mod.data[key(tab, row)] or 0
  if count >= max then return false, "Purchase limit reached." end
  return true
end)
mod.on("shop_bought", function(e)
  local name = key(e.tab, e.row)
  if limits[name] then mod.data[name] = (mod.data[name] or 0) + 1 end
end)
