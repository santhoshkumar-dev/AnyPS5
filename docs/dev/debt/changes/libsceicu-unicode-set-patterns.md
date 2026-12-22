# libSceIcu

## add Functional

- [UnicodeSet patterns](../../../core/libs/prx/libSceIcu/UnicodeSetObject.cpp) - the pattern constructors, `applyPattern(pattern, status)` and `applyPropertyAlias` parse with the bundled ICU 78.1, so sets of Unicode properties follow Unicode 17 where the console's ICU 68 has Unicode 13. The bundled ICU also drops the strings of a negated pattern (`[^{ab}]`), where ICU 68.2 keeps them, and accepts the empty string `{}`, which ICU 68.2 rejects as malformed. `applyPattern` with a parse position or a symbol table and `toPattern` still throw. Unverified on a console. Closes when: compared with the console.
