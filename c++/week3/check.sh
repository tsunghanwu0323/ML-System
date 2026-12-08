#!/usr/bin/env bash
# 驗收腳本
#   ./check.sh       驗收全部步驟
#   ./check.sh 3     只驗收步驟 3
set -u
cd "$(dirname "$0")"
step="${1:-0}"
ok=1

# build <資料夾> [cmake 參數…]：建置；有錯誤或警告都算沒通過
build() {
    local dir="$1"
    shift
    if ! cmake -S . -B "$dir" "$@" > /dev/null; then
        echo "CMake 設定失敗"
        return 1
    fi
    if ! cmake --build "$dir" -j 4 > "$dir/build.log" 2>&1; then
        grep -E "error|Error|undefined|Undefined|multiple definition|duplicate symbol" "$dir/build.log" | head -n 20
        echo
        echo "建置失敗。完整訊息：$dir/build.log"
        return 1
    fi
    if grep -q "warning:" "$dir/build.log"; then
        grep "warning:" "$dir/build.log" | head -n 20
        echo
        echo "建置成功，但有警告。這個練習要求零警告。完整訊息：$dir/build.log"
        return 1
    fi
    return 0
}

# run_tests <資料夾>：執行單元測試
run_tests() {
    if [ "$step" = 0 ]; then "$1/tests"; else "$1/tests" "$step"; fi
}

# wants <步驟>：這次要不要驗收這一步
wants() { [ "$step" = 0 ] || [ "$step" = "$1" ]; }

build build || exit 1
run_tests build || ok=0

# 步驟 5：Release 建置執行效能比較（記錄數字，寫進 README）
if wants 5 && [ "$ok" = 1 ]; then
    echo "---- 步驟 5：擴容策略效能（Release）----"
    build build-release -DSANITIZE=OFF -DCMAKE_BUILD_TYPE=Release && ./build-release/growth_bench || ok=0
fi

# 步驟 7：用 ThreadSanitizer 再跑一次多執行緒測試
if wants 7 && [ "$ok" = 1 ]; then
    echo "---- 步驟 7：ThreadSanitizer ----"
    if build build-tsan -DSANITIZE=OFF -DTSAN=ON; then
        out="$(./build-tsan/tests 7 2>&1)"
        printf '%s\n' "$out" | grep -E "PASS|FAIL|步驟"
        if printf '%s' "$out" | grep -q "ThreadSanitizer"; then
            printf '%s\n' "$out" | grep -A 8 "WARNING: ThreadSanitizer" | head -n 20
            echo "  FAIL  步驟 7  ThreadSanitizer 回報問題"
            ok=0
        else
            echo "  PASS  步驟 7  ThreadSanitizer 沒有警告"
        fi
    else
        ok=0
    fi
fi

echo
if [ "$ok" = 1 ]; then
    echo "✔ 驗收通過"
    exit 0
else
    echo "✘ 還沒通過：看上面標 FAIL 的項目"
    exit 1
fi
