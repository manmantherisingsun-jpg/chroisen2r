/** Resolve whole-unit profile replacement and appended flags under the scorer's option policy. */
export function effectiveUnitArgs(
  profileArgs: string[],
  unit: { profileArgs?: string[]; args?: string[] }
): string[] {
  // An empty replacement intentionally suppresses every global profile flag.
  const args = [...(unit.profileArgs ?? profileArgs), ...(unit.args ?? [])]
  if (args.some((arg) => !arg.startsWith('-') || /^(-o|-c$|-E$|-S$|-M|-x|@)/.test(arg)))
    throw new Error('Only compiler option flags are allowed in a matching profile')
  return args
}
