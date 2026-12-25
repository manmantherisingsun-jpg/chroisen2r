# security

found a way to make the port, the launcher or the build tools do something they shouldn't? please tell us in private first.

## how to report

open the **Security** tab of this repository and press **Report a vulnerability**. that goes to the maintainers only. please don't open a public issue for it, and don't post the details anywhere else until there's a fix.

say what you used (commit, platform), what you did and what happened. a small made-up file that shows the problem helps a lot. never attach an APK, game files, signing keys or a save with personal data in it.

## what counts

- an APK, save file, save archive or mod file that makes the port or the launcher run code, write outside its own folders or read things it has no business reading
- a build tool that downloads or runs something without checking it, or that can be tricked by a file name
- the port talking to a network. it shouldn't: the game's old online service is gone and the port answers those calls itself

## what doesn't

- bugs of the original game that `decomp/` reproduces. they're kept on purpose, that's what the byte check is for. if one of them is dangerous with a hostile file, the fix belongs in `port/`, and we'd like to hear about it
- a mod doing mod things. a mod is code: read it before you turn it on, like any program from a stranger
- anything that needs you to change the source and build it yourself

## what to expect

this is a fan project run in spare time, so there's no promised response time and no bounty. only the latest commit on the main branch gets fixes.
