<div align="center">

```
        _          _
       / \   _ __ | |_ _ __ ___   __ _ _ __
      / _ \ | '_ \| __| '_ ` _ \ / _` | '_ \
     / ___ \| | | | |_| | | | | | (_| | | | |
    /_/   \_\_| |_|\__|_| |_| |_|\__,_|_| |_|

   ·  ·  ·  i t s y   b i t s y   b y t e s  ·  ·  ·
```

**Rétrécir n'importe quel fichier. Le faire revenir à sa taille exacte.**

`B-CPE-110` · C pur · 7 appels système · 0 dépendance · coding style Epitech

</div>

---

## 🐜 Le briefing

Deux binaires, une seule mission :

| | |
|---|---|
| **`antman`** | prend un fichier et le **rétrécit** sur la sortie standard |
| **`giantman`** | prend le fichier rétréci et lui rend **sa taille d'origine, octet pour octet** |

Trois types de cibles : des **paroles de chansons** (`1`), des **pages HTML** (`2`)
et des **images PPM en ASCII** (`3`). Seuls `open`, `read`, `write`, `close`,
`malloc`, `free` et `stat` sont autorisés : tout le reste (mémoire, hachage,
codage, I/O) est fait main.

```sh
make
./antman/antman chanson.txt 1 > mini.data       # 🐜  rétrécir
./giantman/giantman mini.data 1 > chanson.txt   # 🦍  grandir
```

---

## 📉 Le résultat : combien ça rétrécit ?

Taille finale en pourcentage de l'original. **Plus la barre est courte, mieux c'est.**

```
Paroles, 930 octets (Oh! Susanna)
  antman   ███████▍                      29.4 %
  gzip -9  ███████████▏                  44.8 %
  xz -9    █████████████▍                53.8 %

Texte, 120 Ko (Sonnets de Shakespeare)
  antman   ███████                       27.9 %
  gzip -9  █████████▊                    39.2 %
  xz -9    ████████▉                     35.7 %

Page HTML, 113 Ko
  antman   ████▋                         18.6 %
  gzip -9  ██████▋                       26.8 %
  xz -9    █████▉                        23.9 %

Photo en P3, 691 Ko
  antman   ██▍                            9.6 %
  gzip -9  █████▋                        22.7 %
  xz -9    ████▌                         18.3 %

Fond d'écran en P3, 1,1 Mo
  antman   ▊                              3.4 %
  gzip -9  ███                           12.0 %
  xz -9    █▊                             7.2 %

Image synthétique en P3, 129 Ko  →  128 octets
  antman   ▏                              0.1 %
  gzip -9  █████▉                        23.5 %
  xz -9    █▏                             4.9 %
```

**antman bat `gzip -9`, `bzip2 -9` et `xz -9` sur chaque fichier testé.**
L'exemple du sujet, `Maiha hi Maiha hou Maiha ha Maiha ha ha`, passe de
40 à **18 octets**. Une page HTML de 15 Mo rétrécit en 5 secondes.

Détails, chiffres complets et contribution de chaque composant :
[`bonus/README.md`](bonus/README.md).

---

## 🔬 Comment ça rétrécit : le voyage dans le monde quantique

La plupart des compresseurs cherchent des **morceaux répétés**. antman, lui,
**devine le bit suivant**. Plus il devine bien, moins il a besoin d'écrire.
Un bit prédit à 99 % ne coûte que 0,015 bit.

```
                 octet en cours : 'h'  →  0 1 1 0 1 0 0 0
                                              ▲
               on code un bit à la fois ──────┘

  ┌──────────────────────┐
  │ 8 contextes          │   « après "the " on voit souvent ... »
  │ ordres 0 → 6, mots   │──┐
  └──────────────────────┘  │   ┌──────────┐   ┌─────────┐   ┌──────────────┐
  ┌──────────────────────┐  ├──▶│ 2 mixeurs│──▶│ 2 × SSE │──▶│ codeur       │──▶ 0101…
  │ détecteur de refrain │──┘   │ neuronaux│   │ (APM)   │   │ arithmétique │
  │ « ce passage existe  │      └──────────┘   └─────────┘   └──────────────┘
  │   déjà plus haut »   │       apprennent      affinent      écrit le bit
  └──────────────────────┘       en direct       la proba      au prix juste
```

1. **Les contextes.** Pour chaque bit, 8 modèles regardent ce qui précède :
   les 1 à 6 derniers caractères, le mot en cours, le mot précédent. Chacun
   donne une probabilité, apprise au fil du fichier et rangée dans une table
   hachée (une ligne de cache de 64 octets par contexte).
2. **Le détecteur de refrain.** Il retrouve la plus longue répétition du
   texte récent. Dans une chanson, quand le refrain revient, il le voit
   venir et le prédit presque gratuitement.
3. **Les mixeurs.** Deux petits réseaux de neurones pondèrent les avis des
   modèles et apprennent **pendant** la compression qui a raison, et quand.
4. **SSE.** Deux tables corrigent la probabilité finale selon le contexte.
5. **Le codeur arithmétique** écrit chaque bit au prix exact de sa probabilité.

Antman et giantman font **exactement les mêmes calculs** dans le même ordre :
chaque fonction de codage reçoit la vraie donnée (compression) ou `NULL`
(décompression). Le même code sert donc dans les deux sens, et les deux
binaires ne peuvent pas diverger.

### 🎤 Type 1 et 2 : l'amorce

Une chanson fait souvent 1 Ko : trop peu pour que le modèle apprenne. Avant
de commencer, antman et giantman lisent donc un **petit texte intégré au
binaire**, des paroles pour le type 1 et une page HTML type pour le type 2.
C'est le principe du dictionnaire de Brotli. Le modèle démarre en
connaissant déjà `"baby"`, `"tonight"` ou `<div class=`.
Sur une chanson d'1 Ko : **−20 %**.

### 🖼️ Type 3 : démonter l'image

Un fichier P3, c'est des nombres écrits en ASCII. antman le démonte en
trois pièces :

```
P3                     ──▶  en-tête       → modèle texte
# CREATOR: GIMP
400 250
255
255 128 0              ──▶  pixels        → modèle image (1 octet par valeur)
254 127 1              ──▶  séparateurs   → modèle de mise en page
...
```

- **Les pixels** ne sont pas codés directement. antman prédit chaque valeur
  à partir des voisins (prédicteur MED, celui de LOCO-I / JPEG-LS), la
  corrige avec l'erreur du canal précédent (si le rouge a dépassé, le vert
  aussi), puis code **seulement l'écart**. Les contextes regardent les
  erreurs des pixels voisins.
- **Les séparateurs** sont prédits en connaissant la colonne courante et la
  longueur du prochain nombre : un retour à la ligne à 70 colonnes est
  quasi gratuit. Écrite par GIMP, par netpbm ou un pixel par ligne, la même
  image donne la même taille à quelques centaines d'octets près.
- antman **reconstruit lui-même le fichier** et vérifie qu'il est identique
  avant de choisir cette méthode.

### 🛡️ Les cas tordus

| Entrée | Comportement |
|---|---|
| P3 malformé (valeurs > 255, `007`, CRLF, commentaires) | bascule sur le modèle texte |
| P3 minuscule | les deux méthodes sont essayées, la plus petite gagne |
| Binaire, n'importe quel octet | modèle texte, aller-retour exact |
| Données aléatoires (incompressibles) | stockées telles quelles, **+1 octet** : le minimum possible |
| Fichier vide | sortie vide |
| Erreur (argument, fichier, données corrompues) | message sur la sortie d'erreur, code **84** |

---

## 🧪 Vérifié en labo

- ✅ Allers-retours exacts : texte, HTML, P3 sous toutes leurs formes, binaires,
  aléatoire, vide, fichiers en lecture seule
- ✅ AddressSanitizer + UBSan : aucune erreur
- ✅ 240 fichiers corrompus donnés à giantman : aucun plantage
- ✅ Sortie **identique au bit près** entre macOS/clang et Linux/gcc 14
- ✅ `-Wall -Wextra` sans warning, pas de relink
- ✅ Coding style : 20 lignes et 4 paramètres max par fonction, 5 fonctions
  par fichier, 80 colonnes, aucune variable globale modifiable

```sh
./tests/run_tests.sh              # tous les allers-retours + gestion d'erreurs
./bonus/benchmark.sh tests/files  # duel contre gzip, bzip2 et xz
```

---

## 🗺️ La carte

```
.
├── Makefile              construit tout (re, clean, fclean)
├── antman/               main.c + Makefile → ./antman/antman
├── giantman/             main.c + Makefile → ./giantman/giantman
├── include/              buffer.h · engine.h · models.h · itsy.h
├── lib/itsy/             la bibliothèque partagée (libitsy.a)
│   ├── coder.c              codeur arithmétique binaire
│   ├── engine*.c            prédiction et mélange bit par bit
│   ├── table.c              contextes hachés (lignes de cache)
│   ├── mixer.c  apm.c       mixeurs neuronaux et SSE
│   ├── match*.c             détecteur de refrain
│   ├── text_model.c         contextes texte et mots
│   ├── primer.c             amorces paroles et HTML
│   ├── image_*.c            prédicteurs de pixels
│   ├── residuals.c          codage des écarts
│   ├── p3_*.c  separators.c découpage et reconstruction des P3
│   └── compress.c  decompress.c  choix de la méthode
├── tests/                run_tests.sh + fichiers d'exemple libres de droits
└── bonus/                analyse chiffrée + benchmark.sh
```

<div align="center">

```
  🐜  ──────────▶  ·  ──────────▶  🦍
      antman      bits      giantman
```

*Itsy Bitsy Bytes.*

</div>
