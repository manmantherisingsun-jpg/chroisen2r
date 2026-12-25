import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { createHash } from 'node:crypto'
import { mkdirSync, mkdtempSync, readFileSync, writeFileSync } from 'node:fs'
import { join, resolve } from 'node:path'

const root = resolve(import.meta.dirname, '../../..')
const harness = String.raw`
#include "chroisen2r_mod.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern int chroisen2r_mod_init_bulk_sell(const C2rModApi *);
static C2rEventFn callback, policy_callback;
static C2rMerchantSnapshot inventory;
static int enabled=1, claimed, quotes, commits, marks, popup, choice=1;
static uint64_t token, now=1;
static int once_calls;
static unsigned presentation;
static char last_hint[160];
static int once(const char *key){assert(!strcmp(key,"selection_tip"));once_calls++;return once_calls==1;}
static C2rMerchantStatus commit_status;
static void on(const char *name,C2rEventFn fn,void *user){assert(!user);if(!strcmp(name,"merchant"))callback=fn;else {assert(!strcmp(name,"item_removal_policy"));policy_callback=fn;}}
static int is_enabled(const char *id){assert(!strcmp(id,"bulk_sell"));return enabled;}
static unsigned protect_quests=1;
static unsigned setting(const char *id,const char *name){assert(!strcmp(id,"bulk_sell")&&!strcmp(name,"protect_quest_items"));return protect_quests;}
static C2rMerchantStatus claim(void *c,int yes){(void)c;claimed=yes;return C2R_MERCHANT_OK;}
static C2rMerchantStatus cancel(void *c){(void)c;token=0;return C2R_MERCHANT_OK;}
static C2rMerchantStatus show(void *c,unsigned kind){(void)c;assert(!kind||kind==11||kind==57);popup=(int)kind;choice=1;return C2R_MERCHANT_OK;}
static C2rMerchantStatus quote(void *c,uint64_t session,uint64_t revision,const uint32_t *slots,size_t count,C2rSaleQuote *out){
 (void)c;assert(claimed&&session==inventory.session&&revision==inventory.revision);assert(count==1&&slots[0]==0);quotes++;token=(unsigned)quotes;
 *out=(C2rSaleQuote){.size=sizeof(*out),.version=C2R_MERCHANT_VERSION,.id=token,.count=1,.stack_count=1,.stack_quantity=45,.total=7};return C2R_MERCHANT_OK;
}
static C2rMerchantStatus commit(void *c,uint64_t id,C2rSaleQuote *out){(void)c;(void)out;assert(token&&id==token);token=0;commits++;return commit_status;}
static void mark(void *c,unsigned cell){(void)c;assert(cell==0);marks++;}
static void hint(void *c,const char *text){(void)c;snprintf(last_hint,sizeof(last_hint),"%s",text);
 assert(strstr(text,"refusal") || !strcmp(text,"Select") || !strcmp(text,marks ? "Sell 1 (7 Gold)" : "Sell 0 (0 Gold)"));}
static int event(C2rMerchantOp op,int key){
 C2rMerchantEvent e={.size=sizeof(e),.version=C2R_MERCHANT_VERSION,.op=op,.snapshot=&inventory,.key=key,.down=1,.now_ms=now,
 .quote=quote,.commit=commit,.cancel=cancel,.claim_modal=claim,.popup=show,.popup_kind=(unsigned)popup,.choice=(unsigned)choice,.mark=mark,.hint=hint};
 callback(&e,NULL);presentation=e.presentation;return e.handled;
}
static void action(int key){assert(event(C2R_MERCHANT_ACTION,key));}
static void draw(int expected){marks=0;event(C2R_MERCHANT_DRAW,0);assert(marks==expected);}
int main(void){
 C2rModApi api={.version=CHROISEN2R_MOD_API_VERSION,.mod_id="bulk_sell",.c2r_on=on,.c2r_enabled=is_enabled,.c2r_setting=setting,.c2r_data_once=once};
 inventory=(C2rMerchantSnapshot){.size=sizeof(inventory),.version=C2R_MERCHANT_VERSION,.session=1,.revision=1,.depth=3,.capacities={25}};
 inventory.items[0]=(C2rMerchantItem){.slot=0,.occupied=1,.eligible=1,.kind=32,.quantity=45,.price=7};
 inventory.items[1]=(C2rMerchantItem){.slot=1,.occupied=1,.protection=C2R_MERCHANT_EQUIPPED};
 assert(!chroisen2r_mod_init_bulk_sell(&api));assert(callback&&policy_callback);draw(0);assert((presentation&4)&&once_calls==1);
 draw(0);assert((presentation&4)&&once_calls==1);
 action(36);assert(claimed);draw(1);assert((presentation&3)==3&&!(presentation&4));
 action(-16);draw(0);assert(!(presentation&4)&&once_calls==1);
 action(37);draw(0);assert((presentation&3)==1);action(37);assert(claimed&&!popup);action(-16);
 assert(!event(C2R_MERCHANT_ACTION,-4));action(35);assert(claimed);
 action(-5);draw(1);action(-5);draw(0);action(-5);draw(1);
 inventory.cursor=1;action(-5);assert(popup==57);draw(1);action(-16);assert(!popup);
 inventory.cursor=1;
 const unsigned denied[]={C2R_MERCHANT_LOCKED,C2R_MERCHANT_KIND,C2R_MERCHANT_NAME,C2R_MERCHANT_PRICE,C2R_MERCHANT_EMPTY};
 for(unsigned i=0;i<sizeof(denied)/sizeof(*denied);i++){
  inventory.items[1].protection=denied[i];snprintf(inventory.items[1].reason,sizeof(inventory.items[1].reason),"refusal %u",denied[i]);
  action(-5);assert(!popup);draw(1);assert((presentation&8)&&!strcmp(last_hint,inventory.items[1].reason));
  action(36);assert(!popup);draw(1);assert((presentation&8)&&!strcmp(last_hint,inventory.items[1].reason));
  now+=4001;draw(1);assert(!(presentation&8));
 }
 inventory.cursor=0;inventory.items[0].protection=C2R_MERCHANT_VALUABLE;
 action(-5);draw(0);action(-5);draw(1);assert(!popup);inventory.items[0].protection=0;
 inventory.cursor=0;inventory.revision++;event(C2R_MERCHANT_SYNC,0);draw(0);
 action(-5);action(35);assert(popup==11&&quotes==1&&commits==0);action(-5);assert(!popup&&commits==0);draw(1);
 action(35);choice=0;action(-5);assert(commits==1&&!popup);draw(0);
 action(-5);action(35);choice=0;commit_status=C2R_MERCHANT_REFUSED;action(-5);assert(commits==2&&!popup);draw(0);
 action(-5);assert(commits==2);action(35);action(-16);assert(commits==2);draw(1);
 action(35);inventory.revision++;choice=0;action(-5);assert(commits==2&&!popup);draw(0);
 action(-16);assert(!claimed);enabled=0;assert(!event(C2R_MERCHANT_ACTION,35));draw(0);
 enabled=1;assert(!chroisen2r_mod_init_bulk_sell(&api));assert(callback&&policy_callback);draw(0);assert(once_calls==2&&!(presentation&4));
 puts("PASS whole-stack marks/highlight, stack revision clears, original grid marks/unmark, protected refusal, revision, cancel, fresh commit once, refusal no retry, disabled");return 0;
}
`

const policyHarness = String.raw`
/* QUEST_FIXTURES */
#include "chroisen2r_mod.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern int chroisen2r_mod_init_bulk_sell(const C2rModApi *);
static C2rEventFn callback;
static int enabled=1, denials;
static const char *case_name="baseline";
static char reason[160];
static C2rItemRemovalSnapshot s;
static C2rItemRemovalRequest requests[125];
static C2rItemRemovalEvent e;
static void on(const char *name,C2rEventFn fn,void *user){
 assert(!user);if(!strcmp(name,"item_removal_policy"))callback=fn;else assert(!strcmp(name,"merchant"));
}
static int is_enabled(const char *id){assert(!strcmp(id,"bulk_sell"));return enabled;}
static unsigned protect_quests=1;
static unsigned setting(const char *id,const char *name){assert(!strcmp(id,"bulk_sell")&&!strcmp(name,"protect_quest_items"));return protect_quests;}
static void deny(void *context,const char *text){
 assert(context==&denials);denials++;snprintf(reason,sizeof(reason),"%s",text);
}
static void reset(void){
 memset(&s,0,sizeof(s));memset(requests,0,sizeof(requests));enabled=1;protect_quests=1;
 s.size=sizeof(s);s.version=C2R_ITEM_REMOVAL_VERSION;s.main_progress=70;
 for(unsigned i=0;i<C2R_ITEM_REMOVAL_QUESTS;i++)s.quests[i]=(C2rItemRemovalQuest){.slot=i,.id=65535};
 s.quests[0]=(C2rItemRemovalQuest){.slot=0,.id=70,.type=5,.kind=33,.item_id=23,.required=1,.goal=1};
 s.items[0]=(C2rItemRemovalItem){.slot=0,.kind=33,.id=23,.quantity=1,.unlocked=1};
 requests[0]=(C2rItemRemovalRequest){0,1};
 e=(C2rItemRemovalEvent){.size=sizeof(e),.version=C2R_ITEM_REMOVAL_VERSION,
 .operation=C2R_ITEM_REMOVAL_BULK_SALE,.phase=C2R_ITEM_REMOVAL_COMMIT,.snapshot=&s,
 .requests=requests,.request_count=1,.opaque_context=&denials,.deny=deny};
}
static void check(int expected){
 C2rItemRemovalSnapshot before=s;C2rItemRemovalRequest batch[125];memcpy(batch,requests,sizeof(batch));
 C2rItemRemovalEvent event_before=e;
 denials=0;reason[0]=0;callback(&e,NULL);
 if(denials!=expected)fprintf(stderr,"%s: expected %d denials, got %d\n",case_name,expected,denials);
 assert(denials==expected);assert(!memcmp(&e,&event_before,sizeof(e)));
 assert(!memcmp(&s,&before,sizeof(s))&&!memcmp(requests,batch,sizeof(batch)));
 if(expected)assert(reason[0]&&strstr(reason,"quest"));
}
int main(void){
 C2rModApi api={.version=CHROISEN2R_MOD_API_VERSION,.mod_id="bulk_sell",.c2r_on=on,.c2r_enabled=is_enabled,.c2r_setting=setting};
 assert(C2R_ITEM_REMOVAL_VERSION==1);
 assert(chroisen2r_mod_init_bulk_sell(NULL));
 C2rModApi invalid=api;invalid.version=0;assert(chroisen2r_mod_init_bulk_sell(&invalid));
 invalid=api;invalid.c2r_on=NULL;assert(chroisen2r_mod_init_bulk_sell(&invalid));
 invalid=api;invalid.c2r_enabled=NULL;assert(chroisen2r_mod_init_bulk_sell(&invalid));
 invalid=api;invalid.c2r_setting=NULL;assert(chroisen2r_mod_init_bulk_sell(&invalid));
 assert(!chroisen2r_mod_init_bulk_sell(&api));assert(callback);
 for(unsigned op=C2R_ITEM_REMOVAL_BULK_SALE;op<=C2R_ITEM_REMOVAL_BULK_SALE;op++)for(unsigned phase=1;phase<=2;phase++){
  reset();e.operation=op;e.phase=phase;check(1);
  enabled=0;check(0);enabled=1;
  protect_quests=0;check(0);protect_quests=1;check(1);
  /* Both stale-incomplete and stale-complete counters must protect possession. */
  s.quests[0].progress=1;check(1);s.quests[0].progress=255;check(1);
  s.items[0].quantity=2;check(0);requests[0].quantity=2;check(1);
 }
 reset();s.items[1]=(C2rItemRemovalItem){.slot=1,.kind=33,.id=23,.quantity=1,.unlocked=1};
 check(0);requests[1]=(C2rItemRemovalRequest){1,1};e.request_count=2;check(1);
 s.items[1].unlocked=0;e.request_count=1;check(1);
 reset();s.items[0].quantity=2;requests[1]=requests[0];e.request_count=2;check(1);
 s.items[0].quantity=3;check(0);
 reset();requests[0].quantity=0;check(0);requests[0].quantity=1;
 requests[0].slot=125;check(0);
 reset();s.items[0].quantity=0;check(1);requests[0].quantity=0;check(0);
 /* Main identity comes from progress; side identities are independent of it. */
 case_name="main identity independent of progress";reset();s.main_progress=69;check(1);
 case_name="generic all eight slots";
 for(unsigned slot=0;slot<C2R_ITEM_REMOVAL_QUESTS;slot++){
  reset();s.quests[slot]=s.quests[0];
  if(slot)s.quests[0]=(C2rItemRemovalQuest){.slot=0,.id=65535};
  s.quests[slot].slot=slot;s.quests[slot].id=slot?901:70;
  s.quests[slot].item_id=23;s.items[0].id=23;
  s.quests[slot].required=3;s.quests[slot].goal=3;s.items[0].quantity=4;
  check(0);requests[0].quantity=2;check(1);
  for(unsigned progress=0;progress<=255;progress++){
   s.quests[slot].progress=progress;check(1);
  }
  s.items[0].quantity=2;requests[0].quantity=1;check(1);
  s.items[0].kind=26;check(0);s.items[0].kind=33;
  s.items[0].id=24;check(0);s.items[0].id=23;
  s.quests[slot].id=65535;check(0);
 }
 case_name="normalized zero required";reset();s.quests[0].required=0;check(1);
 case_name="required goal boundary";
 for(unsigned required=1;required<=255;required++){
  reset();s.quests[0].required=required;s.quests[0].goal=required;
  s.items[0].quantity=required+1;check(0);requests[0].quantity=2;check(1);
 }
 case_name="sum simultaneous objectives";reset();
 for(unsigned i=1;i<8;i++){s.quests[i]=s.quests[0];s.quests[i].slot=i;s.quests[i].id=800+i;}
 s.items[0].quantity=9;check(0);requests[0].quantity=2;check(1);
 s.quests[7].item_id=148;check(0);
 case_name="sum all inventory slots and entire batch";reset();
 for(unsigned i=0;i<125;i++){
  s.items[i]=(C2rItemRemovalItem){.slot=i,.kind=33,.id=23,.quantity=1,.unlocked=1};
  requests[i]=(C2rItemRemovalRequest){i,1};
 }
 e.request_count=124;check(0);e.request_count=125;check(1);
 requests[124].quantity=0;check(0);s.items[124].unlocked=0;check(1);
 case_name="wide duplicate quantity accumulation";reset();
 s.items[0].quantity=UINT32_MAX;
 requests[0].quantity=UINT32_MAX;requests[1]=requests[0];e.request_count=2;check(1);
 case_name="wide carried quantity accumulation";reset();
 s.items[0].quantity=UINT32_MAX;
 s.items[1]=s.items[0];s.items[1].slot=1;
 requests[0].quantity=UINT32_MAX;check(0);
 requests[1]=(C2rItemRemovalRequest){1,UINT32_MAX};e.request_count=2;check(1);
 case_name="maximum simultaneous reserve";reset();
 for(unsigned i=0;i<8;i++){
  s.quests[i]=s.quests[0];s.quests[i].slot=i;s.quests[i].id=i;
  s.quests[i].required=255;s.quests[i].goal=255;
 }
 s.items[0].quantity=2041;check(0);requests[0].quantity=2;check(1);
 case_name="equipment identity";reset();s.quests[0].kind=26;s.items[0].kind=26;check(1);
 s.items[0].kind=33;check(0);
 case_name="invalid objective";
 reset();s.quests[0].type=4;check(0);
 reset();s.quests[0].type=7;check(0);
 reset();s.quests[0].required=0;s.quests[0].goal=0;check(0);
 reset();s.quests[0].slot=8;check(0);
 reset();s.quests[0].slot=1;check(0);
 reset();s.quests[0].required=256;s.quests[0].goal=256;check(0);
 reset();s.quests[0].goal=2;check(0);
 case_name="empty batch";reset();e.request_count=0;check(0);
 case_name="invalid transport";
 reset();e.request_count=126;check(0);
 reset();e.version=2;check(0);
 reset();s.version=2;check(0);
 reset();e.size=0;check(0);
 reset();s.size=0;check(0);
 reset();e.operation=99;check(0);
 reset();e.phase=99;check(0);
 reset();e.deny=NULL;check(0);
 reset();e.snapshot=NULL;check(0);
 reset();e.requests=NULL;check(0);
 callback(NULL,NULL);
 case_name="ordinary sale and discard remain original";
 reset();e.operation=C2R_ITEM_REMOVAL_SALE;check(0);
 e.operation=C2R_ITEM_REMOVAL_DISCARD;check(0);
 case_name="live quest change between preview and commit";
 reset();e.phase=C2R_ITEM_REMOVAL_PREVIEW;s.quests[0].type=7;check(0);
 e.phase=C2R_ITEM_REMOVAL_COMMIT;s.quests[0].type=5;check(1);
 s.quests[0].id=65535;check(0);
 case_name="catalog requirements";
 for(unsigned i=0;i<sizeof(fixtures)/sizeof(fixtures[0]);i++){
  const QuestFixture *f=&fixtures[i];
  reset();s.main_progress=71;
  s.quests[0]=(C2rItemRemovalQuest){.slot=0,.id=65535};
  unsigned slot=f->side?7:0;
  s.quests[slot]=(C2rItemRemovalQuest){.slot=slot,.id=f->quest_id,.type=5,
   .kind=f->kind,.item_id=f->item_id,.required=f->required,.goal=f->required};
  s.items[0].kind=f->kind;s.items[0].id=f->item_id;
  s.items[0].quantity=f->required;check(1);
  s.items[0].quantity=f->required+1;check(0);
  requests[0].quantity=2;check(1);requests[0].quantity=1;
  s.items[0].kind=f->kind+1;check(0);s.items[0].kind=f->kind;
  s.items[0].id=f->item_id+1;check(0);s.items[0].id=f->item_id;
  s.quests[slot].type=7;check(0);
 }
 case_name="future Ralph helmet all copies";
 const unsigned stages[]={0,69,70,71,191};
 for(unsigned n=0;n<sizeof(stages)/sizeof(stages[0]);n++){
  for(unsigned op=C2R_ITEM_REMOVAL_BULK_SALE;op<=C2R_ITEM_REMOVAL_BULK_SALE;op++)for(unsigned phase=1;phase<=2;phase++){
   reset();s.main_progress=stages[n];e.operation=op;e.phase=phase;
   s.quests[0]=(C2rItemRemovalQuest){.slot=0,.id=65535};
   s.items[0].id=149;s.items[0].quantity=100;
   s.items[1]=s.items[0];s.items[1].slot=1;
   int protected_stage=stages[n]<=70||stages[n]>190;
   check(protected_stage);
   requests[0].quantity=0;check(0);
   requests[0]=(C2rItemRemovalRequest){1,1};check(protected_stage);
   enabled=0;check(0);enabled=1;
   protect_quests=0;check(0);protect_quests=1;check(protected_stage);
   s.items[1].kind=26;check(0);s.items[1].kind=33;
   s.items[1].unlocked=0;check(0);s.items[1].unlocked=1;
   /* A loaded unrelated side objective cannot release future stock. */
   s.quests[7]=(C2rItemRemovalQuest){.slot=7,.id=90,.type=5,.kind=33,
    .item_id=23,.required=10,.goal=10};check(protected_stage);
  }
 }
 case_name="helmet after future window with active side objective";reset();
 s.main_progress=71;s.quests[0]=(C2rItemRemovalQuest){.slot=0,.id=65535};
 s.quests[7]=(C2rItemRemovalQuest){.slot=7,.id=90,.type=5,.kind=33,
  .item_id=149,.required=2,.goal=2};
 s.items[0].id=149;s.items[0].quantity=2;check(1);
 s.items[0].quantity=3;check(0);
 s.quests[7].type=7;check(0);
 case_name="future helmet ordinary operations";reset();s.items[0].id=149;
 e.operation=C2R_ITEM_REMOVAL_SALE;check(0);
 e.operation=C2R_ITEM_REMOVAL_DISCARD;check(0);
 case_name="future helmet duplicate batch and transport";reset();
 s.quests[0].type=7;s.items[0].id=149;s.items[0].quantity=UINT32_MAX;
 requests[0].quantity=0;requests[1]=(C2rItemRemovalRequest){0,1};e.request_count=2;check(1);
 requests[1].quantity=0;check(0);requests[1].quantity=1;
 e.version=2;check(0);e.version=C2R_ITEM_REMOVAL_VERSION;
 s.version=2;check(0);s.version=C2R_ITEM_REMOVAL_VERSION;
 e.request_count=126;check(0);e.request_count=2;
 e.size=0;check(0);e.size=sizeof(e);
 s.size=0;check(0);s.size=sizeof(s);
 e.operation=99;check(0);e.operation=C2R_ITEM_REMOVAL_BULK_SALE;
 e.phase=99;check(0);e.phase=C2R_ITEM_REMOVAL_COMMIT;
 e.snapshot=NULL;check(0);e.snapshot=&s;
 e.requests=NULL;check(0);e.requests=requests;
 e.deny=NULL;check(0);
 puts("Bulk sell quest predicate PASS (71 catalog rows and Ralph helmet window)");return 0;
}
`

function createPolicyHarness() {
  const catalog = JSON.parse(
    readFileSync(join(root, 'mods/builtin/bulk_sell/quest-fixtures.json'), 'utf8')
  ) as {
    mainRows: number
    sideRows: number
    requirements: {
      table: string
      available?: boolean
      questId: number
      kind: number
      itemId: number
      required: number
    }[]
  }
  assert.equal(catalog.mainRows, 173)
  assert.equal(catalog.sideRows, 195)
  assert.equal(catalog.requirements.length, 71)
  assert.equal(new Set(catalog.requirements.map((row) => `${row.kind}:${row.itemId}`)).size, 68)
  const loadable = catalog.requirements.filter((row) => row.available !== false)
  assert.equal(loadable.length, 70)
  assert.equal(new Set(loadable.map((row) => `${row.kind}:${row.itemId}`)).size, 67)
  const rows = catalog.requirements.map((row) => {
    assert.ok(row.table === 'main' || row.table === 'side')
    for (const value of [row.questId, row.kind, row.itemId, row.required]) {
      assert.ok(Number.isInteger(value) && value >= 0 && value <= 65535)
    }
    assert.ok(row.required >= 1 && row.required <= 255)
    return `{${row.table === 'side' ? 1 : 0},${row.questId},${row.kind},${row.itemId},${row.required}}`
  })
  return policyHarness.replace(
    '/* QUEST_FIXTURES */',
    `typedef struct { unsigned side,quest_id,kind,item_id,required; } QuestFixture;\nstatic const QuestFixture fixtures[]={${rows.join(',')}};`
  )
}

export function runBulkSellTests(): string {
  const base = join(root, 'out/bulk-sell-quest-policy')
  mkdirSync(base, { recursive: true })
  const output = mkdtempSync(join(base, 'fake-host-'))
  const inputs = [
    'mods/api/chroisen2r_mod.h',
    'mods/api/chroisen2r_merchant.h',
    'mods/api/chroisen2r_item_removal.h',
    'mods/builtin/bulk_sell/quest-fixtures.json',
    'mods/builtin/bulk_sell/mod.c',
    'mods/builtin/bulk_sell/mod.txt',
    'mods/builtin/bulk_sell/test.ts',
    'mods/builtin/bulk_sell/README.md'
  ]
  const hashes = Object.fromEntries(
    inputs.map((path) => [
      path,
      createHash('sha256')
        .update(readFileSync(join(root, path)))
        .digest('hex')
    ])
  )
  const commands: object[] = []
  const receipt = { scope: 'standalone public merchant package fake host', hashes, commands }
  const save = () =>
    writeFileSync(join(output, 'receipt.json'), JSON.stringify(receipt, null, 2) + '\n')
  writeFileSync(join(output, 'fake-host.c'), harness)
  save()
  for (const [scenario, source] of [
    ['ui', harness],
    ['quest-policy', createPolicyHarness()]
  ] as const) {
    writeFileSync(join(output, 'fake-host.c'), source)
    for (const mode of ['normal', 'fatal']) {
      const binary = join(output, `fake-host-${scenario}-${mode}`)
      const compilerArgs = [
        '-std=c11',
        '-Wall',
        '-Wextra',
        '-Werror',
        '-pedantic',
        ...(mode === 'fatal'
          ? [
              '-O1',
              '-g',
              '-fsanitize=address,undefined',
              '-fno-sanitize-recover=all',
              '-fno-omit-frame-pointer',
              '-fno-pie',
              '-no-pie'
            ]
          : ['-O2']),
        '-I',
        join(root, 'mods/api'),
        join(root, 'mods/builtin/bulk_sell/mod.c'),
        join(output, 'fake-host.c'),
        '-o',
        binary
      ]
      for (const [command, argv] of [
        ['cc', compilerArgs],
        [binary, []]
      ] as const) {
        const result = spawnSync(
          command,
          argv,
          {
            cwd: root,
            env: {
              ...process.env,
              ASAN_OPTIONS: 'detect_leaks=1:halt_on_error=1',
              UBSAN_OPTIONS: 'halt_on_error=1:print_stacktrace=1'
            },
            encoding: 'utf8',
            timeout: 60_000,
            maxBuffer: 2 * 1024 * 1024
          }
        )
        commands.push({
          scenario,
          mode,
          command,
          argv,
          status: result.status,
          signal: result.signal,
          error: result.error?.message ?? null,
          stdout: result.stdout,
          stderr: result.stderr
        })
        save()
        assert.ifError(result.error)
        assert.equal(result.status, 0, result.stdout + result.stderr)
      }
    }
  }
  for (const path of inputs)
    assert.equal(
      createHash('sha256')
        .update(readFileSync(join(root, path)))
        .digest('hex'),
      hashes[path],
      `Input changed: ${path}`
    )
  console.log(`Bulk sell fake-host PASS: ${join(output, 'receipt.json')}`)
  return output
}

if (resolve(process.argv[1] ?? '') === import.meta.filename) {
  const args = process.argv.slice(2)
  if (!args.length) console.log('Source only. Use --run for bounded standalone fake-host checks.')
  else {
    assert.deepEqual(args, ['--run'])
    runBulkSellTests()
  }
}
