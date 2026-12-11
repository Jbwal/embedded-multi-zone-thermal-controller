from pathlib import Path

Path("include").mkdir(parents=True, exist_ok=True)
Path("src").mkdir(parents=True, exist_ok=True)

Path("include/shared_mem.h").write_text(
"#ifndef SHARED_MEM_H_\n#define SHARED_MEM_H_\n#endif\n",
encoding="utf-8",
)
Path("src/shared_mem.c").write_text(
'#include "shared_mem.h"\n',
encoding="utf-8",
)
