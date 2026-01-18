#include <json/json.h>

#include <iostream>
#include <fstream>
using namespace std;
using namespace Json;

/*
{
   "luffy",19,170, false,
   {"ace", "sabo"},
   {"sex":"man", "girlfriend":"Hancock"}
}
*/

void writeJson()
{
    Value root; // root对应的是整个json数组

    root.append("luffy"); // 添加字符串

    root.append(19); // 添加整数
    root.append(170); // 添加整数
    root.append(false); // 添加布尔值

    // 添加数组
    Value subArray; // subArray对应的是json数组中的子数组
    subArray.append("ace"); // 添加字符串
    subArray.append("sabo"); // 添加字符串
    root.append(subArray); // 把子数组添加到root数组中

    // 添加对象
    Value subObject; // subObject对应的是json数组中的子对象
    subObject["sex"] = "man"; // 添加键值对，值为字符串  
    subObject["girlfriend"] = "Hancock"; // 添加键值对，值为字符串
    root.append(subObject); // 把子对象添加到root数组中 

 # if 0    // 控制是否输出json字符串
    string jsonString = root.toStyledString(); // 转换为格式化的JSON字符串
    cout << jsonString << endl; // 输出JSON字符串
# else 
    // 使用Writer写入JSON字符串 不带格式化 不带换行
  FastWriter writer; // 创建FastWriter对象
    string jsonString = writer.write(root); // 使用FastWriter写入JSON字符串
#endif
   // write -> ofstream   写入 -> 文件

   // read ->  fstream     读取 -> 文件

  ofstream ofs("test2.json"); // 创建输出文件流对象
  ofs << jsonString; // 将JSON字符串写入文件
    ofs.close(); // 关闭文件流

}


void readJson()
{
      ifstream ifs("test2.json"); // 创建输入文件流对象
        Reader reader; // 创建Reader对象  
        Value root; // 创建Value对象用于存储解析结果
        reader.parse(ifs, root); // 解析JSON文件内容到root对象
           if(root.isArray()) // 检查root是否为数组类型
           {
               for (int  i = 0; i < root.size(); ++i) // 遍历数组元素
               {
                   Value item = root[i]; // 获取数组元素  从数组中取出来的元素也是Value类型
                   if(item.isInt()) // 检查元素是否为整数类型
                   {
                       cout << "int: " << item.asInt() << endl; // 输出整数值
                   }
                   else if(item.isString()) // 检查元素是否为字符串类型
                   {
                       cout << "string: " << item.asString() << endl; // 输出字符串值
                   }
                   else if(item.isBool()) // 检查元素是否为布尔类型
                   {
                       cout << "bool: " << (item.asBool() ? "true" : "false") << endl; // 输出布尔值
                   }
                   else if(item.isArray()) // 检查元素是否为数组类型
                   {
                       for( int j = 0; j < item.size(); ++j ) // 遍历子数组元素
                       {
                           cout << "  sub array string: " << item[j].asString() << endl; // 输出子数组字符串值
                       }
                   }
                   else if(item.isObject()) // 检查元素是否为对象类型
                   {
                      Value::Members keys =item.getMemberNames(); // 获取对象的所有键名
                      for ( const auto& key : keys ) // 遍历键名
                      {
                          cout << "  sub object " << key << " : " << item[key].asString() << endl; // 输出键值对
                      } 
                   }   
                   cout << "----------------" << endl; // 分隔符 
               }
           }
           else if(root.isObject()) // 检查root是否为对象类型
           {
            
           }    
}

int main()
{
    writeJson();  // 写json文件

    readJson();   // 读json文件

    return 0;
}