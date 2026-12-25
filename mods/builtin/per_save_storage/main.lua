-- Per-save public storage: answer the "storage_file" filter with 1 so the host
-- uses exinven<slot>.dat instead of the shared exinven.dat.
local mod = ...
-- The copy from exinven.dat into exinven<slot>.dat stays in the C loader.
mod.filter("storage_file", function(mode, slot)
  return 1
end)
