//./count_demo test.txt   统计字节数，行数，单词数
#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include<errno.h>
#include<string.h>
#include <cctype>   //为了调用isspace函数：用于判断空字符，true为空字符；false为不是
using namespace std;
int main(int argc,char *argv[])   
{
    //1.检查命令行参数，如果错误则给出用法提示
    if(argc!=2)
    {
        cout<<"count:"<<argv[0]<<"+ filepath"<<endl;
        return 1;
    }
    char *filepath=argv[1];
    int fd=open(filepath,O_RDONLY);
    
    //判断fd是否合法
    //cc
    if(fd==-1)
    {
        cout<<"fail to open :"<<strerror(errno)<<endl;
        return 1;
    }

    //定义三个统计变量
    int bytes_count=0;
    int lines_count=0;
    int words_count=0;

    //定义缓冲区
    const int BUFFER_SIZE=4096;
    char buffer[BUFFER_SIZE];
    //接收open()返回值
    int bytes_read;
    //定义状态机，用于统计当前扫描的字符的状态，false为空，true为空
    bool in_word=false;

    while((bytes_read=read(fd,buffer,BUFFER_SIZE))>0)
    {
        //统计字节数
        bytes_count+=bytes_read;

        for(int i=0;i<bytes_read;i++)
        {
            //统计行数
            //临时变量接收buffer里的每一个数据
            char temp=buffer[i];
            if(temp=='\n')
            {
                lines_count++;
            }
            //统计单词数
            //isspace判断遇到的是否为空字符
            if(isspace(temp))
            {
                in_word=false;
            }
            else
            {
                //判断状态机，是否从空字符转换到非空字符，如果是则说明这是一个字符，进行记录（注：判断条件要统一，即都为空->非空；反之亦然）
                if(in_word==false)
                {
                    words_count++;
                    in_word=true;
                }
            }
        }        
    }
    //判断是否发生错误
    if(bytes_read==-1)
    {
        cout<<"error:"<<strerror(errno)<<endl;
        return 1;
    }

    close(fd);
    cout<<"bytes="<<bytes_count<<endl;
    cout<<"lines="<<lines_count<<endl;
    cout<<"words="<<words_count<<endl;
    return 0;
}