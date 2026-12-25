# Quest Recovery

Gives back one quest item you can lose for good. Off by default, and turning it on gives you nothing by itself.

It knows one case: Ralph's Helmet is missing during Ralph's Errand-2 (main quest progress 70).

## How to use it

Open Mods, turn on Quest Recovery and choose Review recovery. No is selected first. Pick Yes and confirm to ask for one helmet, then wait for Saved before you go on.

The request is refused if you already have the item, your bag is full, Storage can't be read or the quest moved on in between. If the helmet is in Storage, take it out instead. No quest rewards, experience or gold are given again, and the quest isn't reset.

The on/off choice is in `mods.dat` next to your saves, so it's shared by all characters there.

## Implementation

The mod only holds the rule (`ralph-helmet-main70`: main progress 70, quest type 5, item kind 33 number 149, one piece). The port asks for it with the `quest_recovery` query, checks bag, Storage and quest state itself, asks again when you confirm, and then adds the item and saves. The mod can't touch files, the network or the save.

Other items would each need a rule of their own, checked against how the game hands the item out.
