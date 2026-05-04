//stat函数   参数：1.path 文件路径（不用fd说明不用open）   2.struct stat *buf（传出参数） 存放文件属性（要传递指针）
//返回值： 成功 0；失败 -1 errno
/*
struct stat {
    dev_t     st_dev;         // 包含文件的设备 ID 
    ino_t     st_ino;         // Inode 编号 
    mode_t    st_mode;        // 文件类型和权限 
    nlink_t   st_nlink;       // 硬链接数 
    uid_t     st_uid;         // 所有者用户 ID 
    gid_t     st_gid;         // 所有者组 ID 
    dev_t     st_rdev;        // 设备 ID (如果是特殊文件) 
    off_t     st_size;        // 总大小，单位为字节 
    blksize_t st_blksize;     // 文件系统 I/O 的块大小 
    blkcnt_t  st_blocks;      // 分配的 512B 块数量 
    
    // 时间戳在新的 POSIX 标准中通常定义为 timespec 结构体，tv_sec：存放秒数；tv_nsec：存放纳秒数
    // 但为了向后兼容，通常可以通过宏直接访问：
    time_t    st_atime;       // 最后访问时间 
    time_t    st_mtime;       // 最后修改时间 
    time_t    st_ctime;       // 最后状态改变时间 
};
*/
//关于st_mode:[ 文件类型区 ]   [ 特殊权限区 ]   [ 读写执行权限区 (rwx) ]
//            4bit            //3bit           //9bit--三种用户的rwx
#include <iostream>
#include <unistd.h>
#include <sys/stat.h>  //包含struct stat结构体
#include <string.h>
#include <errno.h>
#include <ctime>   //包含time_t（64bit的long型）时间戳，localtime，strftime
using namespace std;
int main(int argc,char *argv[])
{
    //判断输入参数是否正确
    if(argc!=2)
    {
        cout<<"请输入正确的stat命令格式"<<endl;
        return 1;
    }
    //创建struct stat结构体接收文件属性
    struct stat buf;

    //接收stat返回值
    int ret;
    ret=stat(argv[1],&buf);

    if(ret==-1)
    {
        cout<<"error:"<<strerror(errno)<<endl;
        return 1;
    }

    //输出文件地址
    cout<<"path: "<<argv[1]<<endl;
    
    //输出文件类型,使用linux底层封装好的宏，如果不使用要对st_mode（16bit）进行复杂的与或运算
    if(S_ISREG(buf.st_mode))
    {
        cout<<"type: regular file"<<endl;
    }
    else if(S_ISDIR(buf.st_mode))
    {
        cout<<"type: directory"<<endl;
    }
    else if(S_ISLNK(buf.st_mode))
    {
        cout<<"type: symbolic link"<<endl;
    }
    else if(S_ISCHR(buf.st_mode))
    {
        cout<<"type: character device"<<endl;
    }
    else
    {
        cout<<"type: other special documents"<<endl;
    }

    //输出文件大小
    cout<<"size: "<<buf.st_size<<"bytes"<<endl;

    //输出修改时间
    //1.从buff中拿出最后修改时间(从 1970 年 1 月 1 日 00:00:00走到文件修改那一刻，一共流逝了多少秒。),数据类型为time_t
    time_t mtime=buf.st_mtim.tv_sec;

    //2.使用localtime函数来将秒拆解为时间（但是C++为了节省内存空间，这个拆解的时间也不能直接使用）
    //函数原型：struct tm *变量名=localtime(const time_t *timer);
    //struct tm 全局的（静态）结构体变量（不用我自己定义）,如果有两个线程同时调用 localtime,数据会覆盖,一般都是用localtime_r
    //创建名为*time_info的指针指向struct tm结构体
    struct tm *time_info=localtime(&mtime);

    /*
    //关于2.有更为安全的函数(更符合实际开发)  localtime_r
    //(1)在本地上实例化一个结构体而非使用全局，这样就不会被覆盖
    struct tm safe_info;
    //要传递指针
    //(2)使用localtime_r函数（多一个指针参数用来表示本地创建的结构体）
    localtime_r(&mtime,&safe_info);

    //与第三步相同
    char buffer2[100];
    strftime(buffer2,sizeof(buffer2),"%Y-%m-%d %H:%M:%S",&safe_info);
    cout<<buffer2<<endl;
    */

    //3.strftime 函数生成正确的时间格式
    /*
    %Y：自动把 tm_year 加上 1900，变成 4 位数年份（如 2026）。
    %m：自动把 tm_mon 加上 1，变成 2 位数月份（如 04）。
    %d：变成日期。
    %H, %M, %S：时、分、秒。
    */
    //创建一个字符串数组接收正确的时间输出
    char time_buffer[100];
    //函数传参：缓冲区，大小，格式，指针（localtime的）
    strftime(time_buffer,sizeof(time_buffer),"%Y-%m-%d %H:%M:%S",time_info);
    cout<<"last modified: "<<time_buffer<<endl;
    return 0;
}
