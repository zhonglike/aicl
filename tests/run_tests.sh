#!/bin/bash
# AICL test suite. Usage: tests/run_tests.sh [path-to-aicl-binary]
# Every check prints PASS/FAIL; exit code = number of failures (capped).
set -u
cd "$(dirname "$0")/.."
AICL="${1:-./dist/aicl}"
PASS=0; FAIL=0; FAILED=""
TMP="$(mktemp -d)"
export AICL_HOME="$TMP/aicl_home"
mkdir -p "$AICL_HOME"

check() { # name expected_substring command...
  local name="$1" expect="$2"; shift 2
  local out
  out="$("$@" 2>&1)"
  if printf '%s' "$out" | grep -qF -- "$expect"; then
    PASS=$((PASS+1)); echo "PASS $name"
  else
    FAIL=$((FAIL+1)); FAILED="$FAILED $name"
    echo "FAIL $name (expected substring: $expect)"
    echo "--- output ---"; echo "$out" | head -20; echo "--------------"
  fi
}
check_exit() { # name expected_exit command...
  local name="$1" expect="$2"; shift 2
  "$@" >/dev/null 2>&1
  local rc=$?
  if [ "$rc" = "$expect" ]; then PASS=$((PASS+1)); echo "PASS $name";
  else FAIL=$((FAIL+1)); FAILED="$FAILED $name"; echo "FAIL $name (exit $rc != $expect)"; fi
}

# --- basic language ---
check hello-aijs "Hello, AICL!" "$AICL" run tests/cases/hello.aijs
check hello-aicl "你好，AICL！" "$AICL" run tests/cases/hello.aicl
check basics-fib "610" "$AICL" run tests/cases/basics.aicl
check basics-sum "5050" "$AICL" run tests/cases/basics.aicl
check basics-array "[1, 3, 5, 8] 4 1" "$AICL" run tests/cases/basics.aicl
check basics-object "小明 19" "$AICL" run tests/cases/basics.aicl
check natural-calc "23" "$AICL" run tests/cases/natural.aijs
check natural-if "及格" "$AICL" run tests/cases/natural.aijs
check natural-formula "25" "$AICL" run tests/cases/natural.aijs
check math-det "-2" "$AICL" run tests/cases/math_science.aicl
check math-molar "18.015" "$AICL" run tests/cases/math_science.aicl
check math-balance "2H2 + O2 -> 2H2O" "$AICL" run tests/cases/math_science.aicl
check math-derivative "6" "$AICL" run tests/cases/math_science.aicl
check errors-try "捕获: 出错了" "$AICL" run tests/cases/errors_ops.aijs
check errors-code "E_MATH" "$AICL" run tests/cases/errors_ops.aijs
check custom-operator "304" "$AICL" run tests/cases/errors_ops.aijs
check parallel-map "[2, 4, 6, 8]" "$AICL" run tests/cases/parallel.aicl
check modules-mixed "42 1.0" "$AICL" run tests/cases/modules/main.aijs
check modules-helper "你好，世界" "$AICL" run tests/cases/modules/main.aijs

# --- .aijs/.aicl equivalence (SPEC §2, dedicated regression) ---
"$AICL" build tests/cases/hello.aijs -o "$TMP/hello1.aicb" >/dev/null 2>&1
"$AICL" build tests/cases/hello.aicl -o "$TMP/hello2.aicb" >/dev/null 2>&1
if cmp -s "$TMP/hello1.aicb" "$TMP/hello2.aicb"; then
  PASS=$((PASS+1)); echo "PASS equivalence-bytecode-identical"
else
  FAIL=$((FAIL+1)); FAILED="$FAILED equivalence-bytecode"; echo "FAIL equivalence-bytecode-identical"
fi
OUT1="$("$AICL" run tests/cases/hello.aijs 2>&1)"
OUT2="$("$AICL" run tests/cases/hello.aicl 2>&1)"
if [ "$OUT1" = "$OUT2" ]; then PASS=$((PASS+1)); echo "PASS equivalence-output-identical";
else FAIL=$((FAIL+1)); FAILED="$FAILED equivalence-output"; echo "FAIL equivalence-output-identical"; fi
cp tests/cases/basics.aicl "$TMP/basics.aijs"
check equivalence-rename "610" "$AICL" run "$TMP/basics.aijs"

# --- bytecode + pack ---
check bytecode-exec "Hello, AICL!" "$AICL" exec "$TMP/hello1.aicb"
"$AICL" pack tests/cases/hello.aicl -o "$TMP/hello_packed" >/dev/null 2>&1
chmod +x "$TMP/hello_packed" 2>/dev/null
check pack-standalone "Hello, AICL!" "$TMP/hello_packed"

# --- diagnostics ---
printf 'INT x = "not a number"\n' > "$TMP/bad.aicl"
check_exit type-error-exit 1 "$AICL" run "$TMP/bad.aicl"
check type-error-msg "类型不符" "$AICL" run "$TMP/bad.aicl"
printf 'RETURN 5\n' > "$TMP/bad2.aijs"
check_exit semantic-exit 1 "$AICL" check "$TMP/bad2.aijs"
check check-ok "检查通过" "$AICL" check tests/cases/hello.aijs
check english-errors "type mismatch" "$AICL" --lang en run "$TMP/bad.aicl"

# --- file IO + data ---
cat > "$TMP/fileio.aijs" <<EOF
write_file("$TMP/data.txt", "AICL 文件测试")
PRINT read_file("$TMP/data.txt")
write_data("$TMP/data.aicdata", {name: "aicl", n: 42})
LET d = read_data("$TMP/data.aicdata")
PRINT d.name, d.n
EOF
check file-io "AICL 文件测试" "$AICL" run "$TMP/fileio.aijs"
check data-io "aicl 42" "$AICL" run "$TMP/fileio.aijs"

# --- network permission gate (default offline) ---
cat > "$TMP/net_off.aijs" <<'EOF'
TRY {
  LET page = NETWORK GET "http://127.0.0.1:18765/"
  PRINT "should not reach"
} CATCH e {
  PRINT "blocked:", e.code
}
EOF
check network-default-off "blocked: E_NETWORK_PERMISSION" "$AICL" run "$TMP/net_off.aijs"

# --- AI backends via mock server ---
python3 tests/mock_ai.py 18765 &
MOCK_PID=$!
sleep 1
cleanup() { kill $MOCK_PID 2>/dev/null; }
trap cleanup EXIT

cat > "$AICL_HOME/config.aicmodel" <<'EOF'
{"backend":"API","api_base":"http://127.0.0.1:18765/v1","model":"mock-model",
 "local_o_base":"http://127.0.0.1:18765","local_o_model":"mock-local",
 "intensity":"HIGH","price_in_per_1k":0.001,"price_out_per_1k":0.002}
EOF
cat > "$TMP/ai_api.aijs" <<'EOF'
LET answer = ASK "什么是 AICL？"
PRINT answer
EOF
check ai-api-mock "mock-answer" env AICL_API_KEY=test-key "$AICL" run "$TMP/ai_api.aijs"
check ai-label "AI 推测" env AICL_API_KEY=test-key "$AICL" run "$TMP/ai_api.aijs"
# cache: second run must hit cache (stats shows cached)
env AICL_API_KEY=test-key "$AICL" run "$TMP/ai_api.aijs" >/dev/null 2>&1
check token-stats "缓存命中" "$AICL" stats
cat > "$TMP/ai_local.aicl" <<'EOF'
LET answer = ASK "本地模型测试" BACKEND LOCAL_O INTENSITY LOW
PRINT answer
EOF
check ai-local-o "local-answer" "$AICL" run "$TMP/ai_local.aicl"
cat > "$TMP/ai_break.aijs" <<'EOF'
LET answer = BREAKTHROUGH "难题" INTENSITY MEDIUM
PRINT answer
EOF
check ai-breakthrough "深度探索" env AICL_API_KEY=test-key "$AICL" run "$TMP/ai_break.aijs"
# missing key error is bilingual and clear (fresh prompt: cache hits need no key)
cat > "$TMP/ai_nokey.aijs" <<'EOF2'
LET answer = ASK "一个从未问过的问题 xyzzy"
PRINT answer
EOF2
check ai-no-key "AICL_API_KEY" env -u AICL_API_KEY "$AICL" run "$TMP/ai_nokey.aijs"

# --- network on (against mock) ---
cat > "$TMP/net_on.aijs" <<'EOF'
NETWORK ON
LET page = NETWORK GET "http://127.0.0.1:18765/"
PRINT page
NETWORK OFF
EOF
check network-on "mock-network-ok" "$AICL" run "$TMP/net_on.aijs"

# --- config never stores plaintext key ---
check_exit config-key-refused 1 "$AICL" config set api_key secret123
check config-show "intensity=HIGH" "$AICL" config show

# --- pkg ---
"$AICL" pkg pack -o "$TMP/test.aicpkg" tests/cases/hello.aijs tests/cases/hello.aicl >/dev/null 2>&1
check pkg-list "hello.aijs" "$AICL" pkg list "$TMP/test.aicpkg"


# --- LOCAL_L command protocol (test double engine, not a real model) ---
cat > "$TMP/fake_engine.sh" <<'EOF3'
#!/bin/bash
read -r first
echo "local-l-protocol-ok"
EOF3
chmod +x "$TMP/fake_engine.sh"
"$AICL" config set local_l_command "$TMP/fake_engine.sh" >/dev/null 2>&1
cat > "$TMP/ai_locall.aijs" <<'EOF3'
PRINT ASK "ping" BACKEND LOCAL_L
EOF3
check ai-local-l-protocol "local-l-protocol-ok" "$AICL" run "$TMP/ai_locall.aijs"

# --- conversions / MODULE exports (tutorial regression 2026-12-16) ---
check conv-int "43 5.0 100分 TRUE" "$AICL" run tests/cases/conversions_module.aicl
check conv-text-name "变量名可以用 text" "$AICL" run tests/cases/conversions_module.aicl
check module-export "2 42" "$AICL" run tests/cases/conversions_module.aicl
check conv-error "转换失败:" "$AICL" run tests/cases/conversions_module.aicl

echo ""

# --- AIAPI / think intensity forms (2026-12-16) ---
check aiapi-set "AIAPI 已设置: https://api.deepseek.com 强度 HIGH" "$AICL" run tests/cases/aiapi_think.aicl
check think-max "思考强度已设为 MAX" "$AICL" run tests/cases/aiapi_think.aicl
check think-low "思考强度已设为 LOW" "$AICL" run tests/cases/aiapi_think.aicl

# --- 0.2.1 stdlib additions ---
check stdlib020-math "10 -1 6 12 120" "$AICL" run tests/cases/stdlib020.aicl
check stdlib020-unique "[1, 2, 3]" "$AICL" run tests/cases/stdlib020.aicl
check stdlib020-flatten "[1, 2, 3, 4]" "$AICL" run tests/cases/stdlib020.aicl
check stdlib020-slice "[2, 3] 你好" "$AICL" run tests/cases/stdlib020.aicl
check stdlib020-text "ababab 007 x.." "$AICL" run tests/cases/stdlib020.aicl
check stdlib020-base64 "QUlDTA== AICL" "$AICL" run tests/cases/stdlib020.aicl

# --- 0.2.2 stdlib additions ---
check stdlib022-prime "TRUE TRUE FALSE FALSE" "$AICL" run tests/cases/stdlib022.aicl
check stdlib022-index "1 -1 2" "$AICL" run tests/cases/stdlib022.aicl
check stdlib022-count "3 3 2" "$AICL" run tests/cases/stdlib022.aicl

# --- 0.2.3 stdlib additions ---
check stdlib023-last-index "3 -1 2" "$AICL" run tests/cases/stdlib023.aicl
check stdlib023-mode "2 b 5" "$AICL" run tests/cases/stdlib023.aicl
check stdlib023-title "Hello Aicl World Ai-native Language" "$AICL" run tests/cases/stdlib023.aicl

# --- 0.2.4 stdlib additions ---
check stdlib024-product "24 1 6" "$AICL" run tests/cases/stdlib024.aicl
check stdlib024-zip '[["a", 1], ["b", 2]]' "$AICL" run tests/cases/stdlib024.aicl
check stdlib024-capitalize "Hello aicl" "$AICL" run tests/cases/stdlib024.aicl

# --- 0.2.5 stdlib additions ---
check stdlib025-chunk "[[1, 2], [3, 4], [5]] []" "$AICL" run tests/cases/stdlib025.aicl
check stdlib025-swap "hELLO aicl" "$AICL" run tests/cases/stdlib025.aicl
check stdlib025-palindrome "TRUE FALSE TRUE" "$AICL" run tests/cases/stdlib025.aicl

# --- 0.2.6 stdlib additions ---
check stdlib026-rotate "[3, 4, 5, 1, 2] [5, 1, 2, 3, 4] 好你" "$AICL" run tests/cases/stdlib026.aicl
check stdlib026-take "[1, 2] 你好世" "$AICL" run tests/cases/stdlib026.aicl
check stdlib026-drop "[3, 4, 5] 界" "$AICL" run tests/cases/stdlib026.aicl

# --- 0.2.7 stdlib additions ---
check stdlib027-take-last "[4, 5] 世界 [1]" "$AICL" run tests/cases/stdlib027.aicl
check stdlib027-drop-last "[1, 2, 3] 你" "$AICL" run tests/cases/stdlib027.aicl
check stdlib027-intersperse "[1, 0, 2, 0, 3] a-b-c []" "$AICL" run tests/cases/stdlib027.aicl

# --- 0.2.8 stdlib additions ---
check stdlib028-enumerate "[[0, 10], [1, 20]] [[0, \"你\"], [1, \"好\"]] []" "$AICL" run tests/cases/stdlib028.aicl
check stdlib028-pairwise "[[1, 2], [2, 3]] [[\"a\", \"b\"], [\"b\", \"c\"]] []" "$AICL" run tests/cases/stdlib028.aicl
check stdlib028-replicate "[7, 7, 7] [] [\"好\", \"好\"]" "$AICL" run tests/cases/stdlib028.aicl

# --- 0.2.9 stdlib additions ---
check stdlib029-window "[[1, 2], [2, 3], [3, 4]] [\"你好世\", \"好世界\"] []" "$AICL" run tests/cases/stdlib029.aicl
check stdlib029-unzip "[[1, 2], [\"a\", \"b\"]] [[], []]" "$AICL" run tests/cases/stdlib029.aicl
check stdlib029-sorted "TRUE FALSE TRUE TRUE" "$AICL" run tests/cases/stdlib029.aicl

# --- 0.2.10 stdlib additions ---
check stdlib0210-cumsum "[1, 3, 6, 10] [] [1.5, 4]" "$AICL" run tests/cases/stdlib0210.aicl
check stdlib0210-diff "[3, 5, 7] [] []" "$AICL" run tests/cases/stdlib0210.aicl
check stdlib0210-argsort "[1, 3, 2, 0] [1, 0, 2] []" "$AICL" run tests/cases/stdlib0210.aicl

# --- 0.2.11 stdlib additions ---
check stdlib0211-cumprod "[1, 2, 6, 24] [] [2, 1, -3]" "$AICL" run tests/cases/stdlib0211.aicl
check stdlib0211-quantile "1 2.5 4" "$AICL" run tests/cases/stdlib0211.aicl
check stdlib0211-linspace "[0, 0.25, 0.5, 0.75, 1] [2] []" "$AICL" run tests/cases/stdlib0211.aicl

# --- 0.2.12 stdlib additions ---
check stdlib0212-dot "32 0 -3" "$AICL" run tests/cases/stdlib0212.aicl
check stdlib0212-transpose "[[1, 4], [2, 5], [3, 6]] [] [[7]]" "$AICL" run tests/cases/stdlib0212.aicl
check stdlib0212-moving-average "[1.5, 2.5, 3.5] [] [2]" "$AICL" run tests/cases/stdlib0212.aicl

# --- 0.2.13 stdlib additions ---
check stdlib0213-argmin "1 0 1" "$AICL" run tests/cases/stdlib0213.aicl
check stdlib0213-argmax "4 0 2" "$AICL" run tests/cases/stdlib0213.aicl
check stdlib0213-normalize "[0, 0.5, 1] [] [0, 0, 0]" "$AICL" run tests/cases/stdlib0213.aicl

# --- 0.2.14 stdlib additions ---
check stdlib0214-geometric-mean "2.0 4.0 5" "$AICL" run tests/cases/stdlib0214.aicl
check stdlib0214-harmonic-mean "2.0 3.0 4.0" "$AICL" run tests/cases/stdlib0214.aicl
check stdlib0214-rms "5.0 0.0 3.0" "$AICL" run tests/cases/stdlib0214.aicl

# --- 0.2.15 stdlib additions ---
check stdlib0215-covariance "1.333333333 -0.25 0.0" "$AICL" run tests/cases/stdlib0215.aicl
check stdlib0215-correlation "1.0 -1.0 1.0" "$AICL" run tests/cases/stdlib0215.aicl
check stdlib0215-weighted-mean "17.5 5.0 5.0" "$AICL" run tests/cases/stdlib0215.aicl

# --- 0.2.16 stdlib additions ---
check stdlib0216-iqr "1.5 0.0 1.0" "$AICL" run tests/cases/stdlib0216.aicl
check stdlib0216-mad "1.0 0.0 0.0" "$AICL" run tests/cases/stdlib0216.aicl
check stdlib0216-trimmed-mean "3.0 2.0 5.0" "$AICL" run tests/cases/stdlib0216.aicl

check help-website "官网：https://zhonglike.tech/aicl/" "$AICL" help
check help-github "GitHub 仓库：https://github.com/zhonglike/aicl" "$AICL" help
check help-aiapi "aiapi(api地址, sk-密钥, high)" "$AICL" help

echo "RESULT: $PASS passed, $FAIL failed${FAILED:+ — failed:$FAILED}"
rm -rf "$TMP"
[ "$FAIL" -eq 0 ]

