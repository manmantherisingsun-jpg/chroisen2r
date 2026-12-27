# writing a mod in C

copy [map_notice](../mods/examples/map_notice/) into `mods/builtin/`. in [port-mods.c](../port/mods/port-mods.c) put `X(map_notice)` after `X(upscaling)` on the last line of `NATIVES(X)`. put `"map_notice",` after the opening brace of `supported[]`. run `pnpm mods:check` and [rebuild](building.md). try `--mod map_notice=1 --mod map_notice.every=1` and walk from the house to town. look for `Maps entered: 1` in the terminal. the town scene can cover the on-screen message.

define `C2R_BUILTIN_ID` before including [chroisen2r_mod.h](../mods/api/chroisen2r_mod.h). use only that API, your own local headers and standard C headers. C runs with the game's privileges. review it before you build.

## startup

the port calls `chroisen2r_mod_init` even for a switched-off C mod. register handlers here and return 0 for success. only enabled mods get callbacks. don't keep pointers into an event after it returns.

```c
static int cap(int price, const int *extra, int count, void *user) {
    return count == 1 && price > 3 ? 3 : price;
}

static void changed(void *payload, void *user) {
    const C2rModApi *api = user;
    api->c2r_game_message("New map");
}

int chroisen2r_mod_init(const C2rModApi *api) {
    if (!api || api->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api->c2r_on("map_changed", changed, (void *)api);
    api->c2r_filter_int("shop_price", cap, NULL);
    return 0;
}
```

the [event and filter names](modding.md#events) work in both languages. `C2rEventFn` gets the payload and your user pointer. `C2rFilterIntFn` gets the current integer, the extra arguments in a zero-based array, their count and your pointer. check the count before reading `extra[0]`.

## the function table

these examples use `const C2rModApi *api`, `const char *id = api->mod_id`, `C2rSettingBounds bounds` and `char err[128] = {0}` in map_notice. check the return value before reading an output.

| call                                                      | what it does                                                                                          |
| --------------------------------------------------------- | ----------------------------------------------------------------------------------------------------- |
| `api->c2r_enabled(id)`                                    | check the switch                                                                                      |
| `api->c2r_setting(id, "every")`                           | read the current number                                                                               |
| `api->c2r_setting_bounds(id, "every", &bounds)`           | fill `default_value`, `minimum`, `maximum` and `step`                                                 |
| `api->c2r_setting_stored(id, "every")`                    | check for a saved value                                                                               |
| `api->c2r_import_setting(id, "every", 2)`                 | use 2 in memory if nothing was saved                                                                  |
| `api->c2r_store_setting(id, "every", 3, err, sizeof err)` | change it and save it                                                                                 |
| `api->c2r_clear_setting(id, "every", err, sizeof err)`    | restore the default and remove the saved choice                                                       |
| `api->c2r_game_notice("Saved", 2)`                        | show a colored line                                                                                   |
| `api->c2r_game_save()`                                    | try to save, 1 on success                                                                             |
| `api->c2r_game_add_chro(1)`                               | request a reward during a kill or quest completion                                                    |
| `api->c2r_game_try_pickup(1)`                             | try a pickup during drop processing                                                                   |
| `api->c2r_game_default_scope(&scope, 800, 480, 60, 2, 1)` | calculate a `C2rScope` from width, height, columns, menu and option                                   |
| `api->c2r_game_scope(view)`                               | apply a live camera view and refresh it                                                               |
| `api->c2r_game_draw_layer(&image, 40, 40)`                | draw the original dungeon map into a `C2rImage` during hud_draw                                       |
| `api->c2r_input_actions("keyboard", actions, 1)`          | install a keyboard table of up to 64 static `C2rInputAction` entries. this replaces the current table |
| `api->c2r_data_once("selection_tip")`                     | reserved for bulk_sell. only this key works here. 1 means first use, 0 already seen, -1 unavailable   |

## payloads

the type names below are the casts to use inside a callback. for example, `C2rTick *tick = payload;` lets you read `tick->frame`. check pointers before using them. some fields are only present for one operation. a field listed as unused stays zero or null in this port.

| event                                 | type and fields                                                                                | example                                                              |
| ------------------------------------- | ---------------------------------------------------------------------------------------------- | -------------------------------------------------------------------- |
| tick, drop_tick                       | C2rTick • frame                                                                                | `tick->frame % 6 == 0`                                               |
| frame                                 | C2rFrame • now_ms, loaded, menu, popup, dungeon_active, ended, blocked, fading, saved (unused) | `frame->loaded && frame->ended && !frame->blocked && !frame->fading` |
| map_changed, level_up, quest_rewarded | null                                                                                           | `payload == NULL`                                                    |
| quest_completed                       | C2rQuestCompleted • side, id, first_time                                                       | `quest->side && quest->first_time` checks a side quest               |
| enemy_killed                          | C2rEnemyKilled • enemy_id, level, x, y, boss, kind, player_level                               | `enemy->boss && enemy->level >= enemy->player_level`                 |
| shop_bought                           | C2rShopBought • item_id, tab, row                                                              | `buy->tab == 1 && buy->row == 0`                                     |
| attack_input                          | C2rAttackInput • path, down, release_all                                                       | `attack->down && !attack->release_all`                               |
| input_activity                        | C2rInputActivity • path, family, now_ms                                                        | `activity->path == C2R_INPUT_CONTROLLER`                             |
| overlay_draw                          | C2rOverlay                                                                                     | `overlay->binding_count > 0`                                         |
| present                               | C2rPresent                                                                                     | `present->linear = 1` asks for smoothing                             |
| hud_layout, hud_draw                  | C2rHudLayer                                                                                    | `layer->visible && layer->screen` before drawing                     |

### picture and input

- `C2rImage` has width, height and RGB565 pixels. the top left pixel is `image.pixels[0]`.
- `C2rPresent` has pixels, width, height, pitch_pixels, target_width and target_height. write into out within out_capacity pixels and set out_width and out_height. this port leaves can_prescale at 0, so nearest_scale has no effect. set the output size before requesting smoothing. see [upscaling](../mods/builtin/upscaling/mod.c).
- `C2rHudLayer` has name, width, height, columns, rows, visible, screen, rect, handled and result. set `layer->handled = 1` after drawing or filling rect with x, y, width and height for the map button. see [big_minimap](../mods/builtin/big_minimap/mod.c).
- `C2rInputAction` has name, label and default_key. `static const C2rInputAction actions[] = {{"menu", "Menu", "M"}};` shows one row. keep the full list from [keyboard_shortcuts](../mods/builtin/keyboard_shortcuts/mod.c) when editing it.
- `C2rOverlay` has screen, now_ms, field, family, bindings, binding_count, hud_centers and action_layout. shortcut_kinds, context, text, event_skip_visible and event_skip_center aren't filled here. `C2rHudActions` gives width, height, percent, centers and sizes. `overlay->action_layout.centers[0][0]` is the attack button's x position when loaded.
- `C2rBindingPrompt` has action, keyboard, controller, button and hold. given a binding `b` and `char label[64]`, try these [drawing helpers](../mods/api/binding-hint.h). 3 selects keyboard labels. `0xffff` is white.

```c
if (c2r_binding_available(b, 3)) {
    c2r_binding_prompt_label(b, 3, 0, label);
    int width = c2r_binding_prompt_width(overlay, b, 3, 0);
    c2r_binding_hint(overlay, b, 3, 60, 24, width, 0, 255);
}
C2rImage *screen = &overlay->screen;
c2r_binding_pixel(screen, 1, 1, 0xffff, 255);
c2r_binding_line(screen, 4, 4, 8, 0, 0xffff, 255);
c2r_binding_shape(screen, 8, 8, 24, 12, 2, 0xffff, 255, 0);
c2r_binding_letters(screen, "OK", 8, 32, 0xffff, 255);
c2r_binding_letters_fit(screen, "OK", 8, 48, 0xffff, 255, 12);
```

### camera

[camera_zoom](../mods/builtin/camera_zoom/mod.c) uses `C2rSceneEvent`. read `event->operation` first. these are separate event names.

| event           | fields to use                                                       | example                                            |
| --------------- | ------------------------------------------------------------------- | -------------------------------------------------- |
| settings_loaded | directory                                                           | `event->directory != NULL`                         |
| scene_scope     | scope, width, height, columns, rows, menu, option, refresh_map, map | `event->refresh_map && event->map.known`           |
| options_changed | operation                                                           | `event->operation == C2R_OPTIONS_CHANGED`          |
| scene_ready     | game                                                                | `event->game && event->game->loaded`               |
| camera_control  | game, wheel, notches, handled, result                               | `event->wheel && event->notches > 0` means zoom in |
| scene_scale     | source, screen, value, handled, result                              | `event->value == 150` checks for 150%              |

mod_id, setting, following_pixel, error and error_size are unused here. the setting read and write enum entries have no matching dispatch.

- `C2rGameView` has width, height, menu, loaded, world_loaded, columns, rows, camera_option, option_save_request, scope, error and map. `view->option_save_request = 1` requests a write.
- `C2rScope` has percent, width and height. `view->scope.percent == 100` means normal size.
- `C2rMapFacts` has known, id, kind, dungeon and sets. `view->map.known && view->map.kind == 0` checks for town. the nine image selectors use 255 for none.

### selling and recovery

these hooks belong to the built-in features. use the linked implementations for complete callbacks. the short tests below show how to read their inputs. never keep the callbacks or their contexts.

**merchant** uses [C2rMerchantEvent](../mods/api/chroisen2r_merchant.h). [bulk_sell](../mods/builtin/bulk_sell/mod.c) handles sync, action and draw. check `e->snapshot && e->op == C2R_MERCHANT_ACTION` before reading a sale action.

- the host supplies size, version, op, key, snapshot, popup_kind, choice and now_ms. the mod can set handled, result and presentation. quote, commit, cancel, claim_modal and popup take context. mark and hint take draw_context. see `e->hint(e->draw_context, "Select")` for a draw call.
- unused here are width, height, resize_generation, down, up, repeat, pointer_phase, x, y, wheel, image, bindings, binding_count, text_context and text. contexts can be null.
- `C2rMerchantSnapshot` has size, version, session, revision, gold, capacities, items, active_bag, cursor and depth. `e->snapshot->items[0].eligible` is the sale decision for the first slot.
- `C2rMerchantItem` has slot, bag, kind, id, grade, level, strength, occupied, eligible, protection, quantity, price, name and reason. `item->protection & C2R_MERCHANT_VALUABLE` tests for warnings. price covers the whole stack.
- `C2rSaleQuote` has size, version, id, count, valuable_count, stack_count, stack_quantity and total. `sale->valuable_count > 0` means show a warning before confirming.

**item_removal_policy** uses [C2rItemRemovalEvent](../mods/api/chroisen2r_item_removal.h) during bulk sale preview and commit. read size, version, operation, phase, snapshot, requests and request_count. `removal->deny(removal->opaque_context, "Keep this item")` refuses a sale. see [the host](../port/mods/game-merchant.c).

- `C2rItemRemovalSnapshot` has size, version, main_progress, items and quests. `removal->snapshot->items[0].unlocked` checks the first slot.
- `C2rItemRemovalItem` has slot, kind, id, quantity and unlocked. `owned->quantity > 1` checks for a stack.
- `C2rItemRemovalQuest` has slot, id, type, kind, item_id, required, goal and progress. `task->progress < task->goal` checks progress.
- `C2rItemRemovalRequest` has slot and quantity. check `removal->request_count` before reading `removal->requests[0].slot`.

**quest_recovery** uses [C2rQuestRecoveryEvent](../mods/api/chroisen2r_quest_recovery.h). check size, version and phase, then read snapshot. [quest_recovery](../mods/builtin/quest_recovery/mod.c) fills rule and sets available. `query->phase == C2R_QUEST_RECOVERY_QUERY` asks for a rule. the host decides whether to give the item.

- `C2rQuestRecoverySnapshot` has size, version, main_progress, type, kind, id, required and goal. `query->snapshot.main_progress == 70` checks the supported quest.
- `C2rQuestRecoveryRule` has size, version, key, label, main_progress, type, kind, id, required, goal and quantity. `query->rule.quantity == 1` checks for a single replacement.
