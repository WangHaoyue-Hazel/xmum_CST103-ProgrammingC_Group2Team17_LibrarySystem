#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
build() { "${CC:-cc}" -std=c11 -Wall -Wextra -Werror -pedantic "$@"; }
build main.c -o "$tmp/demo"
printf 'abc\n9\n1x\n1\n2\n3\n4\n5\n6\n7\n8\n0\n' | "$tmp/demo" > "$tmp/log"
test "$(grep -c 'Enter an integer' "$tmp/log")" -eq 3
test "$(grep -c 'TODO' "$tmp/log")" -eq 8
for op in 'Add New Book' 'Register New Member' 'Display All Books' 'Search Book' 'Borrow Book' 'Return Book' 'View Member Details' 'Pay Fine'; do
    grep -F '] '"$op" "$tmp/log" >/dev/null
done
"$tmp/demo" </dev/null | grep 'Goodbye' >/dev/null
cat > "$tmp/check.c" <<'END'
#define main demo_main
#include "main.c"
#undef main
#include <assert.h>
int main(void) {
    initData();
    assert(findBook("B1")==-1 && findMember("M1")==-1);
    strcpy(books[book_count++].ID,"B1");
    strcpy(members[member_count++].member_ID,"M1");
    assert(findBook("B1")==0 && findMember("M1")==0);
    assert(findBook("B")==-1 && findMember("m1")==-1);
    char text[6];
    readString("",text,sizeof text);
    assert(!strcmp(text,"A B C"));
    assert(readInt("",1,365)==365);
    assert(readCents("")==1);
    assert(readCents("")==150);
    assert(readCents("")==2147483647);
    return 0;
}
END
build -I. "$tmp/check.c" -o "$tmp/check"
printf 'abcdef\n   \nA B C\n0\n366\n365\n0\n-2\n1.123\nNaN\n0.01\n1.5\n21474836.48\n99999999999999999\n21474836.47\n' | "$tmp/check" > "$tmp/check.log"
grep 'positive RM' "$tmp/check.log" >/dev/null
echo 'PASS: demo dispatch, EOF, lookup, text, integer and cents'
