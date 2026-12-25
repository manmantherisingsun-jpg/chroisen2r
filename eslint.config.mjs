import js from '@eslint/js'
import tseslint from 'typescript-eslint'

export default tseslint.config(
  { ignores: ['node_modules/**', 'out/**', 'vendor/**', 'third_party/**'] },
  js.configs.recommended,
  ...tseslint.configs.recommendedTypeChecked,
  {
    files: ['tools/src/**/*.ts', 'mods/**/*.ts'],
    languageOptions: {
      parserOptions: { projectService: true, tsconfigRootDir: import.meta.dirname }
    }
  },
  {
    // This test turns the mod's C formula into JavaScript to run it.
    files: ['mods/builtin/game_speed/test.ts'],
    rules: { '@typescript-eslint/no-implied-eval': 'off' }
  }
)
