#include <iostream>
#include <unistd.h>
#include <string.h>
#include <string>     //使用STL中的string是为了可以直接拼接字符串
#include <errno.h>
#include <dirent.h>
using namespace std;

void search_dir(string current_path,string keyword)
{
    DIR *dir=opendir(current_path.c_str());         
    if(dir==nullptr)
    {
        return;
    }
    struct dirent *entry;

    //读出当前目录下的每一个，并且对其操作
    while((entry=readdir(dir))!=nullptr)
    {
        if(strcmp(entry->d_name,".")==0||strcmp(entry->d_name,"..")==0)
        {
            continue;
        }
        //在os中路径识别很简单，只要是/分隔就认为是路径
        string full_path=current_path+"/"+entry->d_name;      //路径拼接

        //检测匹配的文件名
        //strstr用于找到是否存在关键词（不用完全相等），strcmp用于精准搜索（需要完全相等）;二者都是查找成功后返回指针
        if(strstr(entry->d_name,keyword.c_str())!=nullptr)
        {
            //查找到后输出文件路径
            cout<<full_path<<" ";
        }

        //判断是否是目录文件，如果是就向下递归（深度优先搜索）
        if(entry->d_type=DT_DIR)
        {
            search_dir(full_path,keyword);
        }
    }
    closedir(dir);
}

int main(int argc,char *argv[])
{
    if(argc!=3)
    {
        cout<<"error"<<endl;
        return 1;
    }
    search_dir(argv[1],argv[2]);
    return 0;
}