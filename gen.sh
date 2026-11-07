#!/bin/bash
# Usage : ./gen.sh NOMBRE DESORDRE [FICHIER]
#   NOMBRE   : nombre d'éléments (nombres distincts, entre 0 et 9999 minimum)
#   DESORDRE : entre 0 et 1 (0 = trié, 1 = trié à l'envers)
#   FICHIER  : fichier de sortie (défaut : args.txt)
# Exemple : ./gen.sh 500 0.2

if [ $# -lt 2 ] || [ $# -gt 3 ]; then
	echo "Usage: $0 NOMBRE DESORDRE [FICHIER]" >&2
	exit 1
fi

N=$1
D=$2
OUT=${3:-args.txt}
MAXVAL=$(( N > 10000 ? N * 10 : 10000 ))

if ! [[ $N =~ ^[0-9]+$ ]] || [ "$N" -lt 1 ]; then
	echo "Erreur: NOMBRE doit être un entier >= 1" >&2
	exit 1
fi
if ! awk -v d="$D" 'BEGIN { exit !(d ~ /^[0-9]*\.?[0-9]+$/ && d >= 0 && d <= 1) }'; then
	echo "Erreur: DESORDRE doit être entre 0 et 1" >&2
	exit 1
fi

shuf -i 0-$((MAXVAL - 1)) -n "$N" | sort -n | awk -v n="$N" -v d="$D" '
{ v[NR - 1] = $1 }
END {
	srand()
	total = n * (n - 1) / 2
	target = int(d * total + 0.5)

	# répartition des inversions sur les positions (table de Lehmer)
	nfree = 0
	for (i = 0; i < n; i++) {
		cap[i] = n - 1 - i
		cnt[i] = 0
		if (cap[i] > 0)
			free[nfree++] = i
	}
	rem = target
	while (rem > 0) {
		k = int(rand() * nfree)
		i = free[k]
		room = cap[i] - cnt[i]
		add = 1 + int(rand() * room)
		if (add > rem)
			add = rem
		cnt[i] += add
		rem -= add
		if (cnt[i] == cap[i]) {
			free[k] = free[nfree - 1]
			nfree--
		}
	}

	# construction de la permutation
	for (i = 0; i < n; i++)
		rk[i] = i
	left = n
	for (i = 0; i < n; i++) {
		c = cnt[i]
		res[i] = v[rk[c]]
		for (j = c; j < left - 1; j++)
			rk[j] = rk[j + 1]
		left--
	}

	# sortie et vérification du désordre obtenu
	line = ""
	inv = 0
	for (i = 0; i < n; i++) {
		line = line (i ? " " : "") res[i]
		for (j = i + 1; j < n; j++)
			if (res[i] > res[j])
				inv++
	}
	print line
	real = (total > 0) ? inv / total : 0
	printf "%d nombres, désordre voulu %.4f, obtenu %.4f\n", n, d, real > "/dev/stderr"
}' > "$OUT"
