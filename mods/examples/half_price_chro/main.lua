-- The shop asks for a price; we answer with half of it, rounded up.
local mod = ...
mod.filter("shop_price", function(price, item_id)
  return (price + 1) // 2
end)
