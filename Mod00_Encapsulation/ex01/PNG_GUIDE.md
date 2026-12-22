# Come si scrive un PNG a mano (C++98, senza librerie)

Spiegazione a livelli: prima l'idea generale, poi i pezzi, poi i byte uno per uno.
In fondo c'è un PNG vero di 4 pixel scomposto byte per byte, da usare come confronto.

---

## Livello 1: l'idea in una frase

Un'immagine è una **griglia di quadratini colorati** (i pixel). Ogni colore è fatto di 3 numeri da 0 a 255: quanto **R**osso, quanto **V**erde (G), quanto **B**lu.

| Colore | R | G | B |
|---|---|---|---|
| rosso | 255 | 0 | 0 |
| bianco | 255 | 255 | 255 |
| nero | 0 | 0 | 0 |

Un file PNG è semplicemente **la lista di questi numeri, riga per riga**, chiusa in una "busta" standard. La busta dice a chi apre il file: "sono un PNG, sono largo tot e alto tot, ecco i colori, e questi sono i controlli per capire se mi sono rovinato".

---

## Livello 2: i pezzi della busta

Pensa a un **pacco con dentro delle scatole etichettate**:

```
┌─────────────────────────────────────────────┐
│ 1. TIMBRO "sono un PNG"     (sempre uguale)  │
├─────────────────────────────────────────────┤
│ 2. scatola IHDR → "sono 2x2, colori RGB"     │
├─────────────────────────────────────────────┤
│ 3. scatola IDAT → i colori dei pixel         │
├─────────────────────────────────────────────┤
│ 4. scatola IEND → "fine, non c'è altro"      │
└─────────────────────────────────────────────┘
```

Ogni scatola si chiama **chunk**, e tutte le scatole sono fatte allo stesso modo:

```
[ quanto è grande il contenuto ] [ nome della scatola ] [ contenuto ] [ sigillo di controllo ]
```

Il **sigillo** (CRC) è un numero calcolato dal contenuto. Il programma che apre il file lo ricalcola: se non coincide, il file è corrotto.

Per scrivere un PNG ti servono quindi solo quattro cose:
1. scrivere il timbro;
2. saper costruire una scatola generica, cioè una funzione unica riutilizzata per tutti e tre i chunk;
3. preparare il contenuto di IHDR e di IDAT;
4. saper calcolare il sigillo.

---

## Livello 3: ogni pezzo nel dettaglio

### 3.1 Concetto preliminare: come si scrive un numero grande in byte

Un byte vale da 0 a 255. Per numeri più grandi, come una larghezza di 500, servono più byte. Il PNG usa sempre **4 byte**, con il pezzo **più grande per primo** (si chiama *big-endian*, come quando scrivi "500" mettendo prima le centinaia):

```
500 = 0x000001F4  →  byte: 00 00 01 F4
```

Per estrarre i 4 byte da un numero si usano gli shift:

```cpp
(n >> 24) & 0xFF	// primo byte (il più "grosso")
(n >> 16) & 0xFF
(n >> 8)  & 0xFF
 n        & 0xFF	// ultimo byte
```

Il tuo PC salva i numeri in memoria al contrario (*little-endian*). Per questo non puoi scrivere direttamente un `int` nel file: devi scomporlo a mano come qui sopra. Ti conviene scrivere una funzioncina tipo `pushU32(vector, numero)` e usarla ovunque.

### 3.2 Il timbro (signature)

Sono sempre questi 8 byte, senza eccezioni:

```
89 50 4E 47 0D 0A 1A 0A
    P  N  G \r \n     \n
```

Non devi calcolare niente, li copi e basta. Contiene `\r\n` e `\n` apposta: se un programma trasforma gli a-capo, il timbro si rompe e il danno si nota subito.

### 3.3 La scatola generica (chunk)

```
[lunghezza: 4 byte] [tipo: 4 lettere] [dati: N byte] [CRC: 4 byte]
```

- **lunghezza** = N, cioè conta **solo i dati**.
- **tipo** = 4 lettere ASCII: `IHDR`, `IDAT`, `IEND`.
- **CRC** = sigillo calcolato su **tipo + dati**, senza la lunghezza.

Esempio: IEND non ha dati, quindi è sempre:

```
00 00 00 00   49 45 4E 44   AE 42 60 82
lunghezza=0     "IEND"       CRC (sempre questo)
```

È un buon test: se la tua funzione CRC sul testo `"IEND"` restituisce `AE 42 60 82`, funziona.

### 3.4 IHDR: la carta d'identità (13 byte di dati)

```
[larghezza 4B] [altezza 4B] [8] [2] [0] [0] [0]
```

| byte | significato | valore |
|---|---|---|
| 4 | larghezza in pixel | es. 2 → `00 00 00 02` |
| 4 | altezza in pixel | es. 2 → `00 00 00 02` |
| 1 | bit per colore | `8` = ogni canale è un byte (0–255) |
| 1 | tipo di colore | `2` = RGB (3 byte per pixel) |
| 1 | compressione | `0` (l'unico valore che esiste) |
| 1 | filtro | `0` (l'unico che esiste) |
| 1 | interlacciamento | `0` = no |

Gli ultimi tre valori sono sempre `0`, quindi in pratica decidi solo larghezza e altezza.

### 3.5 I pixel grezzi

Parti da un `std::vector<unsigned char>` con dentro R, G, B, R, G, B… Si va riga per riga **dall'alto in basso** e, dentro ogni riga, da sinistra a destra.

Prima di ogni riga devi aggiungere **un byte in più, il "filtro"**. Il PNG permette trucchi che rendono i dati più comprimibili, ma tu metti `0`, che significa "nessun trucco":

```
immagine 2x2:   rosso  verde
                blu    bianco

riga 0:  00 | FF 00 00 | 00 FF 00
riga 1:  00 | 00 00 FF | FF FF FF
         ^filtro
```

In totale fai `altezza × (1 + larghezza × 3)` byte, qui 2 × 7 = 14.

⚠️ **Attenzione con il grafico:** nell'immagine la **y cresce verso il basso**, mentre nel grafico cresce verso l'alto. Quando disegni un punto ti serve una conversione tipo `yImmagine = altezza - 1 - yGrafico` (più eventuali margini e scala).

### 3.6 IDAT: perché non posso mettere direttamente i pixel?

Lo standard PNG dice che i dati in IDAT **devono essere in formato zlib**, il formato di compressione dei file `.zip`/`.gz`. Implementare una vera compressione è complicato. Per fortuna zlib permette anche blocchi **"non compressi"**: in pratica avvolgi i tuoi dati in una piccola intestazione e li lasci così come sono.

Il file viene più grande del normale, ma è un PNG perfettamente valido.

Lo stream zlib è fatto così:

```
78 01                          ← intestazione zlib (copiala così)
─── per ogni blocco (massimo 65535 byte di dati) ───
01 o 00                        ← 01 se è l'ULTIMO blocco, 00 altrimenti
LEN  (2 byte)                  ← quanti byte ci sono in questo blocco
NLEN (2 byte)                  ← LEN con tutti i bit invertiti (~LEN), è un controllo
[i dati]
────────────────────────────────────────────────────
ADLER-32 (4 byte)              ← secondo controllo, sui dati grezzi totali
```

⚠️ **Trappola principale:** LEN e NLEN sono in **little-endian**, cioè con il byte piccolo per primo. È l'unico posto del PNG dove succede, perché vengono dal formato zlib e non dal PNG. Per 14 byte:

```
LEN  = 14     = 0x000E → si scrive 0E 00
NLEN = ~14    = 0xFFF1 → si scrive F1 FF
```

Se l'immagine supera 65535 byte grezzi (succede già con circa 150×150 pixel), devi spezzarla in più blocchi. Tutti hanno `00` davanti tranne l'ultimo, che ha `01`.

### 3.7 I due "sigilli": Adler-32 e CRC32

Sono due checksum, cioè numeri che riassumono i dati: se cambia anche un solo byte, cambia anche il risultato.

**Adler-32**: il più semplice, usato da zlib in fondo a IDAT. Si calcola sui **dati grezzi** (quelli con i byte filtro), non sui blocchi:

```
a = 1
b = 0
per ogni byte:
    a = (a + byte) % 65521
    b = (b + a)    % 65521
risultato = b * 65536 + a        // cioè (b << 16) | a
```

**CRC32**: usato da ogni chunk PNG. È più complesso, ma si scrive in poche righe. Prima prepari una tabella di 256 numeri (una volta sola):

```
per n da 0 a 255:
    c = n
    ripeti 8 volte:
        se c è dispari:  c = 0xEDB88320 ^ (c >> 1)
        altrimenti:      c = c >> 1
    tabella[n] = c
```

Poi, per calcolare il CRC di una sequenza di byte:

```
crc = 0xFFFFFFFF
per ogni byte:
    crc = tabella[(crc ^ byte) & 0xFF] ^ (crc >> 8)
risultato = crc ^ 0xFFFFFFFF
```

Per capire il CRC non serve la matematica sotto, che usa i polinomi. Basta sapere che è un algoritmo standard e che il numero `0xEDB88320` è fisso.

In C++98 non c'è `uint32_t`. Usa `unsigned long` e, se serve, applica `& 0xFFFFFFFF` per restare a 32 bit.

---

## Livello 4: un PNG vero, byte per byte

Immagine 2×2: rosso, verde / blu, bianco. Sono 82 byte in tutto, verificati: `file` la riconosce come `PNG image data, 2 x 2, 8-bit/color RGB`.

```
── SIGNATURE ──
89 50 4E 47 0D 0A 1A 0A

── IHDR ──
00 00 00 0D                     lunghezza = 13
49 48 44 52                     "IHDR"
00 00 00 02                     larghezza = 2
00 00 00 02                     altezza = 2
08 02 00 00 00                  8 bit, RGB, 0, 0, 0
FD D4 9A 73                     CRC

── IDAT ──
00 00 00 19                     lunghezza = 25
49 44 41 54                     "IDAT"
   78 01                        intestazione zlib
   01                           ultimo blocco, non compresso
   0E 00                        LEN = 14 (little-endian!)
   F1 FF                        NLEN = ~14
   00 FF 00 00 00 FF 00         riga 0: filtro, rosso, verde
   00 00 00 FF FF FF FF         riga 1: filtro, blu, bianco
   1F EE 05 FB                  Adler-32 dei 14 byte
DE DD EC 2B                     CRC

── IEND ──
00 00 00 00 49 45 4E 44 AE 42 60 82
```

Verifica della lunghezza di IDAT: 2 (zlib) + 5 (blocco) + 14 (dati) + 4 (Adler) = **25 = 0x19** ✓

### Ricreare il file di esempio

Questo comando ricrea `esempio.png` da questi byte, così puoi confrontarlo con il tuo output:

```bash
echo "89504E470D0A1A0A0000000D4948445200000002000000020802000000FDD49A73000000194944415478 01010E00F1FF00FF000000FF00000000FFFFFFFF1FEE05FBDEDDEC2B0000000049454E44AE426082" | xxd -r -p > esempio.png
```

Poi:

```bash
xxd tuo.png              # guardi i byte
cmp tuo.png esempio.png  # nessun output = identici
```

---

## Scrivere il file in C++98

```cpp
std::ofstream	file(nome.c_str(), std::ios::out | std::ios::binary);	// c_str(): in C++98 non accetta std::string

if (!file)
	throw std::runtime_error("impossibile aprire il file");

// mai operator<< per i dati binari: file << 255 scrive i caratteri '2' '5' '5'
file.write(reinterpret_cast<const char *>(&buffer[0]), buffer.size());	// &buffer[0]: .data() non esiste in C++98
																		// e su un vector vuoto è undefined behavior
if (!file)
	throw std::runtime_error("errore in scrittura");
```

- `std::ios::binary`: non trasforma `\n` in `\r\n` (su Linux non cambia nulla, su Windows sì).
- Conviene costruire ogni chunk in un `std::vector<unsigned char>` e scriverlo con un solo `write`: il CRC va calcolato su tipo + dati, quindi è comodo avere tutto già in memoria.

---

## Come procedere

1. Scrivi `pushU32` e la signature, poi controlla con `xxd`.
2. Scrivi la CRC32 e prova `"IEND"`: deve venire `AE 42 60 82`.
3. Scrivi la funzione generica del chunk e genera IHDR: deve coincidere con quello qui sopra.
4. Scrivi l'Adler-32 sui 14 byte dell'esempio: deve venire `1F EE 05 FB`.
5. Costruisci IDAT e genera l'immagine 2×2: deve essere **identica byte per byte** all'esempio (`cmp tuo.png esempio.png`).
6. Solo a quel punto passi a immagini grandi (più blocchi) e al disegno del grafico: scala, margini, y invertita, linee con Bresenham.

## Strumenti utili

- `xxd file.png | head`: i byte del file.
- `file file.png`: se legge l'IHDR mostra dimensioni e tipo di colore.
- `pngcheck -v file.png`: dice quale chunk o CRC è sbagliato (`sudo apt install pngcheck`).
