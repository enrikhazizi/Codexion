#!/usr/bin/env bash
# Codexion stress test suite
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BIN="$ROOT/codexion"
TIMEOUT="${TIMEOUT:-120}"
PASS=0
FAIL=0
SKIP=0

log() { printf '[%s] %s\n' "$(date +%H:%M:%S)" "$*"; }

run_case() {
	local name="$1"
	shift
	local deadline="$1"
	shift

	log "RUN  $name (timeout ${deadline}s): $*"
	if timeout "$deadline" "$BIN" "$@" >"/tmp/codexion_stress_${name}.out" 2>&1; then
		log "PASS $name"
		PASS=$((PASS + 1))
	else
		local rc=$?
		if [[ $rc -eq 124 ]]; then
			log "FAIL $name — timed out after ${deadline}s"
		else
			log "FAIL $name — exit $rc"
		fi
		tail -n 20 "/tmp/codexion_stress_${name}.out" || true
		FAIL=$((FAIL + 1))
	fi
}

validate_output() {
	local name="$1"
	local outfile="/tmp/codexion_stress_${name}.out"

	if [[ ! -s "$outfile" ]]; then
		log "FAIL $name — empty output"
		FAIL=$((FAIL + 1))
		PASS=$((PASS - 1))
		return
	fi

	if grep -qE 'burned out|finished working' "$outfile"; then
		log "OK   $name — simulation terminated cleanly"
	else
		log "WARN $name — no burnout/finished marker (may still be valid)"
	fi

	if grep -qE 'has taken a dongle.*has taken a dongle' "$outfile"; then
		log "WARN $name — interleaved log lines detected"
	fi
}

if [[ ! -x "$BIN" ]]; then
	log "Building codexion..."
	make -C "$ROOT" re
fi

log "=== Codexion stress tests (global timeout per case: ${TIMEOUT}s) ==="

# README examples
run_case "readme_edf" 30 4 10000 1000 500 500 3 200 edf
validate_output "readme_edf"
run_case "readme_fifo" 30 4 10000 1000 500 500 3 200 fifo
validate_output "readme_fifo"
run_case "single_coder" 15 1 2000 200 100 100 99 0 edf
validate_output "single_coder"

# Scale: many coders, both schedulers
for n in 10 25 50 100; do
	for sched in edf fifo; do
		run_case "scale_${n}_${sched}" "$TIMEOUT" \
			"$n" 30000 50 20 20 5 10 "$sched"
		validate_output "scale_${n}_${sched}"
	done
done

# Tight burnout (contention stress)
run_case "tight_burnout_edf" 60 8 3000 200 100 100 10 50 edf
validate_output "tight_burnout_edf"
run_case "tight_burnout_fifo" 60 8 3000 200 100 100 10 50 fifo
validate_output "tight_burnout_fifo"

# High cooldown
run_case "high_cooldown" 90 6 60000 100 50 50 8 500 edf
validate_output "high_cooldown"

# Zero cooldown, fast cycles
run_case "zero_cooldown_burst" 60 12 20000 10 5 5 20 0 fifo
validate_output "zero_cooldown_burst"

# Repeated identical runs (flakiness / hang detection)
log "=== Repeated run batch (20x, 6 coders, edf) ==="
repeat_fail=0
for i in $(seq 1 20); do
	if ! timeout 45 "$BIN" 6 15000 80 30 30 4 25 edf \
		>/tmp/codexion_repeat.out 2>&1; then
		log "FAIL repeat run $i"
		repeat_fail=$((repeat_fail + 1))
	fi
done
if [[ $repeat_fail -eq 0 ]]; then
	log "PASS repeat batch (20/20)"
	PASS=$((PASS + 1))
else
	log "FAIL repeat batch ($repeat_fail/20 failed)"
	FAIL=$((FAIL + 1))
fi

# Parallel instances (process-level stress)
log "=== Parallel instances (8 concurrent, 5 coders each) ==="
parallel_fail=0
for i in $(seq 1 8); do
	(
		timeout 45 "$BIN" 5 12000 60 25 25 3 15 edf \
			>"/tmp/codexion_parallel_${i}.out" 2>&1
	) &
done
wait_jobs=0
for job in $(jobs -p); do
	if ! wait "$job"; then
		parallel_fail=$((parallel_fail + 1))
	fi
	wait_jobs=$((wait_jobs + 1))
done
if [[ $parallel_fail -eq 0 ]]; then
	log "PASS parallel batch (8/8)"
	PASS=$((PASS + 1))
else
	log "FAIL parallel batch ($parallel_fail/8 failed)"
	FAIL=$((FAIL + 1))
fi

log "=== Summary: $PASS passed, $FAIL failed, $SKIP skipped ==="
exit "$([[ $FAIL -eq 0 ]] && echo 0 || echo 1)"
