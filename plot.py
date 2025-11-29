import matplotlib.pyplot as plt
import re
import os
import sys

print(f"当前工作目录: {os.getcwd()}")
print(f"脚本所在目录: {os.path.dirname(os.path.abspath(__file__))}")
def read_statistics(filename):
    print(f"正在查找文件: {filename}")
    if not os.path.exists(filename):# 检查文件是否存在
        print(f"文件不存在: {filename}")
        script_dir = os.path.dirname(os.path.abspath(__file__))
        alt_path = os.path.join(script_dir, filename)
        print(f"尝试查找: {alt_path}")
        if os.path.exists(alt_path):
            filename = alt_path
            print(f"找到文件: {filename}")
        else:
            print(f"错误：在以下位置都找不到文件 {filename}")
            return [], []
    print(f"正在读取文件: {filename}")
    words = []
    counts = []
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            content = f.read()
            print("文件内容:")
            print("=" * 50)
            print(content)
            print("=" * 50)
        lines = content.split('\n')
        top5_section = False
        
        for line in lines:
            line = line.strip()
            print(f"处理行: '{line}'")# 查找高频单词部分
            if "高频单词Top5：" in line:
                top5_section = True
                print("找到高频单词部分")
                continue

            if top5_section and line:
                match = re.match(r'(.+?)\s+(\d+)次', line)
                if match:
                    word = match.group(1).strip()
                    count = int(match.group(2))
                    if word != "-":  # 忽略占位符
                        words.append(word)
                        counts.append(count)
                        print(f"找到单词: '{word}', 次数: {count}")
                else:
                    print(f"无法解析行: '{line}'")

                # 只读取前5个有效条目
                if len(words) >= 5:
                    break

    except FileNotFoundError:
        print(f"错误：找不到文件 {filename}")
        return [], []
    except Exception as e:
        print(f"读取文件时出错：{e}")
        return [], []
    print(f"最终结果 - 单词: {words}, 次数: {counts}")
    return words, counts
def plot_top_words(words, counts):
    if not words:
        print("没有找到有效的高频单词数据")
        return
    
    print(f"准备绘制图表: {words} {counts}")
    colors = ['red', 'green', 'blue', 'yellow', 'purple']
    plt.figure(figsize=(10, 6))
    bars = plt.bar(words, counts, color=colors[:len(words)])
    for bar, count in zip(bars, counts):
        plt.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 0.1,
                str(count), ha='center', va='bottom')
        
    plt.title("高频单词统计")
    plt.xlabel("单词")
    plt.ylabel("出现次数")
    plt.grid(axis='y', alpha=0.3)
    plt.tight_layout()
    output_file = "top5.png"
    plt.savefig(output_file, dpi=300)
    print(f"图表已保存为: {output_file}")
    plt.show()
    if os.path.exists(output_file):
        print(f"验证: {output_file} 文件已生成")
    else:
        print(f"警告: {output_file} 文件未生成")

if __name__ == "__main__":
    print("开始执行主程序...")
    words, counts = read_statistics("result.txt")
    plot_top_words(words, counts)
    print("程序执行完毕")