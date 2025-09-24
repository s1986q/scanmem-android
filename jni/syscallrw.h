#ifndef _SYSCALLRW_H_
#define _SYSCALLRW_H_
#include <sys/syscall.h>
#include <sys/uio.h>
#include <dirent.h>
#include <stdio.h>
int getPID(const char *pack_name) {
  int id = -1, pid = -1;
  DIR *dir = 0;
  FILE *file = 0;
  char filename[32] = {0};
  char cmdline[256] = {0};
  struct dirent *entry = 0;

  if (pack_name == NULL) {
    return -1;
  }

  dir = opendir("/proc");
  if (dir == NULL) {
    return -1;
  }

  while ((entry = readdir(dir)) != NULL) {
    id = atoi(entry->d_name);
    if (id > 0) {
      sprintf(filename, "/proc/%d/cmdline", id);
      file = fopen(filename, "r");

      if (file) {
        fgets(cmdline, sizeof(cmdline), file);
        fclose(file);

        if (strcmp(pack_name, cmdline) == 0) {
          pid = id;
          break;
        }
      }
    }
  }
  closedir(dir);
  return pid;
}
size_t mypwritev(int pid,long address, void *buffer, size_t size)
{
	struct iovec iov_WriteBuffer, iov_WriteOffset;
	iov_WriteBuffer.iov_base = buffer;
	iov_WriteBuffer.iov_len = size;
	iov_WriteOffset.iov_base = (void *)address;
	iov_WriteOffset.iov_len = size;
	//return syscall(SYS_process_vm_writev, pid, &iov_WriteBuffer, 1, &iov_WriteOffset, 1, 0);
	return syscall(__NR_process_vm_writev, pid, &iov_WriteBuffer, 1, &iov_WriteOffset, 1, 0);
	
}


size_t mypreadv(int pid,long address, void *buffer, size_t size)
{
	struct iovec iov_ReadBuffer, iov_ReadOffset;
	iov_ReadBuffer.iov_base = buffer;
	iov_ReadBuffer.iov_len = size;
	iov_ReadOffset.iov_base = (void *)address;
	iov_ReadOffset.iov_len = size;
	return syscall(SYS_process_vm_readv, pid, &iov_ReadBuffer, 1, &iov_ReadOffset, 1, 0);
	//return syscall(__NR_process_vm_readv, pid, &iov_ReadBuffer, 1, &iov_ReadOffset, 1, 0);
}

#endif
