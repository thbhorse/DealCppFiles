SetFilePointer(%1,%2,%3,%4=0?FILE_BEGIN)

(HFILE)CreateFile(%1, %2=0? GENERIC_WRITE | GENERIC_READ, %2=0 ? 0, 0, %2=0?OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL , 0)

(HFILE)CreateFile(%1, %2=OF_READ ? GENERIC_READ, %2=OF_READ ? FILE_SHARE_READ, 0, %2=OF_READ ? OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL , 0)

(HFILE)CreateFile(%1, %2=OF_READWRITE?  GENERIC_WRITE|GENERIC_READ, %2=OF_READWRITE ? 0, 0, %2=OF_READWRITE ? OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL , 0)

(HFILE)CreateFile(%1, %2=OF_WRITE? GENERIC_WRITE, %2=OF_WRITE ? 0, 0, %2=OF_WRITE ? OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL , 0)

CreateFile(%1, %2=GENERIC_WRITE? GENERIC_WRITE|GENERIC_READ, %3, %4, %5, %6, %7);

WriteFile(fh, 0, 0, &written, 0)
SetEndOfFile(%2=0?%1)

ReadFile(fh, array, size, &DwReaded, 0)
%1.read(%2, %3)
fh.read(array, size)

关于正则表达式
(partten), 中括号，表明捕获或不捕获
[]表明选中其中的一个字符
{}只能含数字，表达可以出现多少次