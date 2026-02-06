```                    
program                = *line
line                   = [label] [statement] [comment] EOL
label                  = identifier ":"
statement              = instruction / directive / assignment
comment                = ";" *CHAR
instruction            = mnemonic [ operand [, operand] ]
mnemonic               = 1*ALPHA                
operand                = immediate /            ; #$12,#$1234
                         register /             ; X
                         direct /               ; $1234
                         stack-relative /       ; SP+$23
                         direct-indexed /       ; $1234+X
                         indirect /             ; [$1234]
                         indexed-indirect /     ; [$1234+X]
                         register-indirect /    ; [X]
                         post_increment /       ; [X+]
                         pre_decrement          ; [-X]
immediate              = "#" expression
register               = "A" / "X" / "Y" / "F"
direct                 = address-expr
stack-relative         = "SP" "+" address-expr
direct-indexed         = address-expr reg_offset
pc-relative            = "PC" ( "+" / "-" ) address-expr
indirect               = "[" address-expr "]"
indexed-indirect       = "[" address-expr reg_offset "]"
register-indirect      = "[" index-reg "]"
post_increment         = "[" index-reg "+" "]"
pre_increment          = "[" "-" index-reg "]"
reg_offset             = "+" index-reg
index-reg              = "X" / "Y"
directive              = org-directive / 
                         byte-directive / 
                         word-directive / 
                         dword-directive / 
                         string-directive
org-directive          = ".org" expression
byte-directive         = ".byte" expression *("," expression)
word-directive         = ".word" expression *("," expression)
dword-directive        = ".dword" expression *("," expression)
string-directive       = ".string" string
assignment             = identifier "=" expression
identifier             = (ALPHA / "_") *(ALPHA / DIGIT / "_")
string                 = DQUOTE *CHAR DQUOTE
DQUOTE                 = %x22
BIT                    = "0" / "1"
EOL                    = LF / CRLF
LF                     = %x0A
CRLF                   = %x0D %x0A
CHAR                   = %x20-7E                   ; printable ASCII
ALPHA                  = %x41-5A / %x61-7A         ; A-Z / a-z
DIGIT                  = %x30-39                   ; 0-9
HEXDIG                 = DIGIT / 
                         "A" / "B" / "C" / "D" / "E" / "F" /
                         "a" / "b" / "c" / "d" / "e" / "f"
address-expr           = primary-addr [("+" / "-") primary-addr]
primary-addr           = number / non_xy_identifier / "(" expression ")"
non_xy_identifier      = identifier
expression             = logical-or-expr
logical-or-expr        = logical-and-expr *(("||") logical-and-expr)
logical-and-expr       = bitwise-or-expr *(("&&") bitwise-or-expr)
bitwise-or-expr        = bitwise-xor-expr *("|" bitwise-xor-expr)
bitwise-xor-expr       = bitwise-and-expr *("^" bitwise-and-expr)
bitwise-and-expr       = equality-expr *("&" equality-expr)
equality-expr          = relational-expr *(("==" / "!=") relational-expr)
relational-expr        = shift-expr *(("<=" / ">=" / "<" / ">") shift-expr)
shift-expr             = additive-expr *(("<<" / ">>") additive-expr)
additive-expr          = multiplicative-expr *(("+" / "-") multiplicative-expr)
multiplicative-expr    = unary-expr *(("*" / "/" / "%") unary-expr)
unary-expr             = [unary-op] primary-expr
unary-op               = "+" / "-" / "~" / "!"
primary-expr           = number / 
                         identifier / 
                         "(" expression ")" /
                         function-call
function-call          = function "(" arguments ")"
function               = identifier
arguments              = [ argument *("," argument) ]
argument               = expression
number                 = hex-number / 
                         bin-number / 
                         dec-number / 
                         char-literal
hex-number             = "$" 1*HEXDIG / "0x" 1*HEXDIG
bin-number             = "%" 1*BIT / "0b" 1*BIT
dec-number             = [ "-" ] 1*DIGIT
char-literal           = "'" CHAR "'"
```