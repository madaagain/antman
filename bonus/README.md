# Analyse chiffrée

Mesures sur un Apple M4 Pro, build `-O2`. Ratio = taille compressée /
taille d'origine (plus bas = mieux). Temps = compression + décompression.

## Comparaison avec les outils standards

| Fichier                 |    Taille | antman |  gzip -9 | bzip2 -9 |   xz -9 | Temps |
|-------------------------|----------:|-------:|---------:|---------:|--------:|------:|
| amazing_grace.txt       |       907 | 43.2 % |   59.4 % |   59.3 % |  70.1 % | 0.03 s |
| oh_susanna.txt          |       930 | 29.4 % |   44.8 % |   49.1 % |  53.8 % | 0.03 s |
| pop_album.txt           |     7 275 |  8.5 % |   15.3 % |   13.0 % |  15.6 % | 0.03 s |
| sonnets.txt             |   119 936 | 27.9 % |   39.2 % |   32.1 % |  35.7 % | 0.15 s |
| spotify_licenses.html   |    53 728 | 18.6 % |   25.6 % |   24.8 % |  22.7 % | 0.09 s |
| license_fr.html         |   113 030 | 18.6 % |   26.8 % |   22.2 % |  23.9 % | 0.17 s |
| synthetic_netpbm.ppm    |   129 006 |  0.1 % |   23.5 % |   18.6 % |   4.9 % | 0.10 s |
| folder_icon_pixel.ppm   |   639 801 |  4.4 % |    8.7 % |    5.5 % |   6.7 % | 0.43 s |
| aerial_netpbm.ppm       |   691 032 |  9.6 % |   22.7 % |   19.6 % |  18.3 % | 0.75 s |
| sonoma_gimp.ppm         | 1 100 056 |  3.4 % |   12.0 % |    9.6 % |   7.2 % | 0.67 s |

Gros fichier : une page HTML de 15,1 Mo est compressée en 5 s
(173 Ko, contre 179 Ko pour `xz -9`), avec 116 Mo de mémoire au maximum.

## Contribution de chaque composant

Taille totale du corpus (textes et HTML / images) quand un composant est
retiré, à partir de la version finale (65 729 / 131 595 octets) :

| Variante                                   | Textes |  Images |
|--------------------------------------------|-------:|--------:|
| Version finale                             | 65 729 | 131 595 |
| Sans amorce « paroles »                    | 66 038 |       = |
| Sans amorce « HTML »                       | 66 102 |       = |
| Sans modèle de correspondance              | 67 596 |       ≈ |
| Sans étages SSE/APM                        | 66 283 | 132 111 |
| Pixels codés en valeur brute (pas résidus) |      = | 133 952 |

L'amorce pèse peu sur le total mais beaucoup sur les petits fichiers :
`oh_susanna.txt` passe de 340 à 273 octets (−20 %).

## Coût de la mise en page P3

Même image (320×200), trois façons de l'écrire :

| Format                      | Taille P3 | antman |
|-----------------------------|----------:|-------:|
| GIMP (une valeur par ligne) |   691 071 | 68 059 |
| netpbm (lignes de 70 col.)  |   691 032 | 68 269 |
| un pixel par ligne          |   691 032 | 68 022 |

Le modèle des séparateurs connaît la colonne courante et la longueur du
prochain nombre : les retours à la ligne sont presque gratuits.

## Reproduire

```sh
make
./bonus/benchmark.sh <dossier de fichiers>
```

Le type est déduit de l'extension (`.txt` → 1, `.html` → 2, `.ppm` → 3).
