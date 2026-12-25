-- Free Chro shop (cheat): every Chro shop price becomes zero.
-- Returning 0 keeps the original purchase path; only the price changes.
local mod = ...
mod.filter("shop_price", function(price, item_id)
  return 0
end)
