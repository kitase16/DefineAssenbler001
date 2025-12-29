#define 1 as add
#define 2 as sub
#define 3 as jump 
#define 4 as Label
#define 5 as var
#define 6 as xor
#define 7 as jz
#define 8 as print

@Mac
var b 16
xor b -1
@@

@Mic
var c 17
xor b -1
@@

var a 31
xor a -1
add a 5
label Hage
sub a 1
jz a Hoge
jamp Hage
Label Hoge

