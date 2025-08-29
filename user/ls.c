#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

char*
fmtname(char *path)
{
  static char buf[DIRSIZ+1];    // DIRSIZ 是目录项名称的最大长度
  char *p;

  // Find first character after last slash.
  // 找到路径中最后一个斜杠后的第一个字符
  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;

  // Return blank-padded name.
  // 返回空格填充的名称
  if(strlen(p) >= DIRSIZ)
    return p;
  memmove(buf, p, strlen(p));     // 复制文件名到缓冲区
  memset(buf+strlen(p), ' ', DIRSIZ-strlen(p));
  return buf;
}

void
ls(char *path)
{
  char buf[512], *p;
  int fd;
  struct dirent de;    // 目录项结构
  struct stat st;      // 文件状态结构

  if((fd = open(path, 0)) < 0){
    fprintf(2, "ls: cannot open %s\n", path);
    return;
  }
  // 获取文件或目录的状态信息
  if(fstat(fd, &st) < 0){
    fprintf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type){
  case T_FILE:    // 如果是文件
    // 打印：文件名 类型（1=目录，2=普通文件） inode号 大小
    printf("%s %d %d %l\n", fmtname(path), st.type, st.ino, st.size);  
    break;

  case T_DIR:     // 如果是目录
    // 检查路径长度是否超出缓冲区大小
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      printf("ls: path too long\n");
      break;
    }
    strcpy(buf, path);    // 复制路径到缓冲区
    p = buf+strlen(buf);  // 指向路径末尾
    *p++ = '/';           // 添加斜杠，准备添加文件名
    
    // 读取目录项
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0)     // 跳过空目录项
        continue;
      memmove(p, de.name, DIRSIZ);   // 复制目录项的文件名
      p[DIRSIZ] = 0;                 // 添加字符串结束符
      // 获取目录项的状态信息
      if(stat(buf, &st) < 0){
        printf("ls: cannot stat %s\n", buf);
        continue;
      }
      printf("%s %d %d %d\n", fmtname(buf), st.type, st.ino, st.size);
    }
    break;
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  int i;

  if(argc < 2){   // 如果没有参数
    ls(".");      // 列出当前目录内容
    exit(0);
  }
  // 如果有参数，遍历每个参数
  for(i=1; i<argc; i++)
    ls(argv[i]);
  exit(0);
}
