#!/bin/sh
# Assembles the examples in a temporary directory and checks the results.
root=$(cd "$(dirname "$0")/.." && pwd)
bin=${ASSEMBLER:-$root/assembler}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cp "$root"/examples/*.as "$work"
cd "$work" || exit 1
failed=0
check() { if [ "$1" -eq 0 ]; then echo "ok    $2"; else echo "FAIL  $2"; failed=1; fi; }

for name in valid warnings; do
	"$bin" $name >/dev/null 2>&1
	for ext in am ob ent ext; do
		cmp -s $name.$ext "$root/tests/expected/$name.$ext"
		check $? "$name.$ext matches the expected output"
	done
done

for name in errors_operands errors_syntax errors_macro; do
	"$bin" $name >/dev/null 2>log
	[ -s log ] && [ ! -e $name.ob ] && [ ! -e $name.ent ] && [ ! -e $name.ext ]
	check $? "$name reports errors and writes no output files"
done

"$bin" cmp_immediate >/dev/null 2>&1
cmp -s cmp_immediate.ob "$root/tests/expected/cmp_immediate.ob"
check $? "cmp encodes an immediate source and a label target"

# An invalid file must not affect the files that come after it.
rm -f valid.ob
"$bin" errors_syntax valid >/dev/null 2>&1
cmp -s valid.ob "$root/tests/expected/valid.ob"
check $? "a valid file is assembled after an invalid one"

exit $failed
