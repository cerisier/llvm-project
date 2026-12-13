// Test that we use the Windows tokenizer for clang-cl response files. The
// trailing backslash before the space should be interpreted as a literal
// backslash. PR23709



// RUN: printf '%%s\n' '/I%S\Inputs\cl-response-file\ /DFOO=2' > %t.rsp
// RUN: %clang_cl /c -### @%t.rsp -- %s 2>&1 | FileCheck %s

// CHECK: "-I" "{{.*}}\\Inputs\\cl-response-file\\" "-D" "FOO=2"

// Required arguments can start on the next line.
// RUN: printf 'main.obj\n-Xlinker\n/OPT:REF\nother.lib\n' > %t.rsp
// RUN: %clang_cl -### -fuse-ld=lld @%t.rsp 2>&1 | FileCheck %s --check-prefix=LINK
// LINK: "main.obj" "/OPT:REF" "other.lib"

// RUN: printf '/I\r\n"include dir"\r\n' > %t.rsp
// RUN: %clang_cl /c -### @%t.rsp -- %s 2>&1 | FileCheck %s --check-prefix=INCLUDE
// INCLUDE: "-I" "include dir"

// /link consumes -Xlinker as a value. Both /link and -- stop at the newline.
// RUN: printf '/link -Xlinker\n-- main.obj\n/Fechosen.exe\n' > %t.rsp
// RUN: %clang_cl -### -fuse-ld=lld @%t.rsp 2>&1 | FileCheck %s --check-prefix=EOL
// RUN: printf ' -Xlinker\n-- main.obj\n/Fechosen.exe\n' > %t.rsp
// RUN: env CL=/link %clang_cl @%t.rsp -### -fuse-ld=lld 2>&1 | FileCheck %s --check-prefix=EOL
// EOL: "-out:chosen.exe"
// EOL-SAME: "-Xlinker" "main.obj"

// A trailing newline must not let an option consume an argument outside the file.
// RUN: echo -Xlinker > %t.rsp
// RUN: not %clang_cl -### @%t.rsp /OPT:REF main.obj 2>&1 | FileCheck %s --check-prefix=MISSING
// MISSING: error: argument to '-Xlinker' is missing (expected 1 value)
