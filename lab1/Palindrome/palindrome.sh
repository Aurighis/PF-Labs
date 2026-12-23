cd -- "$(dirname -- "${BASH_SOURCE[0]}")" || exit 1

gcc main.c

for i in {0..999}; do
    printf "%d " "$i"
    ./a.out <<<"$i"
done
