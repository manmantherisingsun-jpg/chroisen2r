local mod = ...
mod.filter("shop_price", function(price, item_id)
  local capped = math.min(price, mod.settings.limit)
  print(mod.id, item_id, price, capped)
  return capped
end)
