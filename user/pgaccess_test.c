#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"

#define NPAGES 32

int
main(int argc, char *argv[])
{
  char *buf;
  uint64 abits = 0;

  printf("pgaccess_test starting\n");

  buf = sbrk(NPAGES * PGSIZE);
  if (buf == (char*)-1) {
    printf("pgaccess_test: sbrk failed\n");
    exit(1);
  }

  // Chạm vào trang 1 và trang 17
  buf[1 * PGSIZE] = 11;
  buf[17 * PGSIZE] = 22;

  if (pgaccess(buf, NPAGES, &abits) < 0) {
    printf("pgaccess_test: pgaccess failed\n");
    exit(1);
  }

  printf("pgaccess_test: abits = 0x%lx\n", abits);
  if (abits != ((1ULL << 1) | (1ULL << 17))) {
    printf("pgaccess_test: wrong access bits\n");
    exit(1);
  }

  // Gọi lại lần 2: chưa chạm thêm trang nào -> mong đợi 0
  abits = 0xdeadbeef;
  if (pgaccess(buf, NPAGES, &abits) < 0) {
    printf("pgaccess_test: second pgaccess failed\n");
    exit(1);
  }

  if (abits != 0) {
    printf("pgaccess_test: expected 0 after clear, got 0x%lx\n", abits);
    exit(1);
  }

  printf("pgaccess_test: OK\n");
  exit(0);
}