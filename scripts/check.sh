#!/bin/bash

# 获取项目目录
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
SRC_DIR="${PROJECT_ROOT}/include"

echo "=== Lock-Free 库质量检查工具 ==="
echo "项目根目录: ${PROJECT_ROOT}"

# 0. 自动清理
echo -e "\n[0/4] 正在清理缓存文件 (如 .gch)..."
find "${SRC_DIR}" -name "*.gch" -delete
echo "清理完成。"

# 1. Clang-Format 自动格式化
echo -e "\n[1/4] 正在执行代码格式化 (Google 风格)..."
# 同时匹配 .hpp 和 .cc
find "${SRC_DIR}" \( -name "*.hpp" -o -name "*.cc" \) | xargs clang-format -i --verbose
echo "格式化完成。"

# 2. Clang-Tidy 静态代码检查
echo -e "\n[2/4] 正在运行 Clang-Tidy 检查..."
for file in $(find "${SRC_DIR}" \( -name "*.hpp" -o -name "*.cc" \)); do
    # 针对头文件使用不同的分析模式，防止生成中间文件
    clang-tidy "${file}" -- -std=c++20 -I"${SRC_DIR}" 2>/dev/null
done
echo "Clang-Tidy 检查完成。"

# 3. Clang Static Analyzer (语义分析)
echo -e "\n[3/4] 正在执行 Clang 语义静态分析..."
# 针对头文件增加 -fsyntax-only 确保不产生输出文件
find "${SRC_DIR}" \( -name "*.hpp" -o -name "*.cc" \) | xargs clang++ --analyze -std=c++20 -I"${SRC_DIR}" -fsyntax-only
echo "语义分析完成。"

# 4. 语法合法性校验
echo -e "\n[4/4] 正在执行 C++20 语法合法性校验..."
find "${SRC_DIR}" \( -name "*.hpp" -o -name "*.cc" \) | xargs clang++ -std=c++20 -I"${SRC_DIR}" -fsyntax-only
if [ $? -eq 0 ]; then
    echo "语法检查通过。"
else
    echo "检测到语法错误。"
fi

echo -e "\n=== 所有质量检查已执行完毕 ==="
