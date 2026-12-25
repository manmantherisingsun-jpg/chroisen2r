# Game controllers

Enables host gamepad input and rebinding. Input devices, navigation ownership and original action dispatch remain host services. The command-line controller override keeps precedence.

Name, defaults and settings are in [mod.txt](mod.txt). With the mod off, the game does what the original does.

## Settings

```text
setting = rebind action - "Rebind controls" "Change controller Press and Hold buttons." binding=controller legacy=controller_rebind
```

## Implementation

Native code selects the generic input-device filter before SDL devices are opened. SDL lifetime and configuration remain host services.
