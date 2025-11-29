# 文件内容统计工具

## 功能说明

- 统计文本文件的总行数（忽略空行）
- 统计总单词数
- 找出出现次数≥2的高频单词Top5（忽略大小写）
- 生成统计结果文本文件
- 自动生成高频单词柱状图

## 编译和运行的步骤

1. 在项目根目录的终端上输入：cd D:\CODE\file_stat_tool

2. 然后输入编译命令（使用g++）：g++ -std=c++11 -o file_stat.exe main.cpp

3. 检查是否生成了可执行文件：dir *.exe

4. 运行程序.\file_stat.exe test.txt

5. 检查是否生成了result.txt：dir result.txt

6. 生成图表：python plot.py

7. 检查是否生成了图表：dir *.png

8. 检查matplotlib是否能正常使用
python -c "import matplotlib.pyplot as plt; print('matplotlib可用')"

### 实现过程中遇到的问题及解决方法

1.main.cpp代码无法打开test.txt文件：可能是文件路径问题，可以在终端上输入上述命令
2.编写脚本的难度：学习相关语言关键知识并使用网络搜寻解决问题方法
3.matplotlib图表显示异常：可能是代码有漏洞或着是缺少中文字体支持
