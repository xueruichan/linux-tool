////copy:./copy_demo a.txt b.txt  把 a.txt 的内容复制到 b.txt,如果b.txt不存在则创建
#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
using namespace std;

int main(int argc,char *argv[])
{
    //指令输入格式判断
    if(argc!=3)
    {
        cout<<"Please enter the correct command line format."<<endl;
        return 1;
    }
    //存放源文件地址和目的文件地址
    char *sourcePath=argv[1];
    char *destinationPath=argv[2];
    
    //分别存放两个文件的文件描述符
    int fd1=open(sourcePath,O_RDONLY);
    int fd2=open(destinationPath,O_RDWR|O_CREAT|O_TRUNC,0644);

    //接收read和write的返回值
    int bytes_read;
    int bytes_write;

    //创建缓冲区用于存放读出的数据同时也可以作为待写入的数据的缓冲区
    const int BUFFER_SIZE=4096;
    char buffer[BUFFER_SIZE];
    
    //使用循环边读边写（因为可能文件过大一次无法完成读写）
    while((bytes_read=read(fd1,buffer,BUFFER_SIZE))>0)
    {
        bytes_write=write(fd2,buffer,bytes_read);
    }

    //判断是否发生错误
    if(bytes_read==-1||bytes_write==-1)
    {
        cout<<"error:"<<strerror(errno)<<endl;
        return 1;
    }
    cout<<"复制成功"<<endl;
    close(fd1);
    close(fd2);
    return 0;
}