# Header dispatch benchmark for curl PR #24726

Standalone harness comparing three variants of the HTTP header name
dispatch in `lib/http.c`:

- `initial`: master before the PR, candidates compared through the
  out-of-line `curl_strnequal()`.
- `current`: PR #24726, colon test plus inline `Curl_strnequal()`.
- `fixed`: current plus the anti-duplication commit, where the public
  `curl_strnequal()` delegates to the inline implementation and
  `ncasecompare()` is removed.

This is not part of the curl build. It replicates the dispatch and
candidate order of `http_header()` for the common candidates, with a
realistic 14-header response set in canonical and lowercase form, a
`Date:`-only control, and a public `curl_strnequal()` workload. It also
checks equivalence between the variants: dispatch cases plus generated
`strnequal` inputs including NULL.

## Build and run

Combined binary, all three variants interleaved in one process:

```sh
for v in 0 1 2; do
  gcc -O2 -falign-functions=64 -falign-loops=32 -DVARIANT=$v -c dispatch.c -o dispatch$v.o
  gcc -O2 -falign-functions=64 -falign-loops=32 -DVARIANT=$v -c strequal.c -o strequal$v.o
done
gcc -O2 main.c dispatch0.o dispatch1.o dispatch2.o \
  strequal0.o strequal1.o strequal2.o -o bench
./bench
```

Separate binaries per variant, one workload per invocation
(`0` canonical, `1` lowercase, `2` control, `3` public curl_strnequal),
to interleave processes and avoid code-layout bias:

```sh
for v in 0 1 2; do
  gcc -O2 -falign-functions=64 -falign-loops=32 -DVARIANT=$v \
    single.c dispatch$v.o strequal$v.o -o single$v
done
./single0 0; ./single1 0; ./single2 0
```

Function and loop alignment is forced because, without it, identical
code measured up to 6-8% apart from layout alone.

## Results

gcc 13.3 `-O2`, 21 interleaved rounds per case, rotating order,
medians, two full series. Noise gauge from identical-code cases:
about ±2%.

| Case | Initial | Current | Fixed | Current vs initial | Fixed vs current |
|---|---:|---:|---:|---:|---:|
| 14 headers canonical | 247-249 ns/set | 135-136 | 137 | -45 to -46% | +1.1 to +1.3% |
| 14 headers lowercase | 241-247 ns/set | 133-134 | 134-135 | -45 to -46% | +0.4 to +1.3% |
| Control, Date only | 2.7-2.8 ns | 2.7-2.8 | 2.7-2.8 | ~0% | ~0% |
| `curl_strnequal()` public, 8 pairs | 16.6-16.8 ns/call | 16.5-17.1 | 16.8-17.6 | ~0% | +1.9 to +2.9% |

Equivalence: 30 dispatch cases and 1,200,000 generated `strnequal`
checks, NULL included, no difference between variants.

The anti-duplication change does not affect the header dispatch path;
the only changed path is the public `curl_strnequal()`, within noise
on short pairs.
