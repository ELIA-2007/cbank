# 💰 cbank

**Gestore di portafogli personali da riga di comando, scritto in C.**

`cbank` ti permette di tenere traccia dei tuoi soldi direttamente dal terminale: crea più "portafogli" (conto corrente, contanti, risparmi…), registra entrate e spese, sposta denaro da uno all'altro e controlla il saldo totale con un solo comando.

![C11](https://img.shields.io/badge/C-C11-blue?logo=c)
![Build](https://img.shields.io/badge/build-make-brightgreen)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS-lightgrey)

---

## ✨ Funzionalità

- 📂 Creazione e cancellazione di più portafogli, ognuno con un saldo iniziale
- ➕ Registrazione di **entrate** e ➖ **spese**
- 🔁 **Trasferimenti** tra portafogli, con controllo dei fondi disponibili
- 📊 Visualizzazione del saldo di un singolo portafoglio o del **totale** di tutti
- 💾 Persistenza automatica su file binario (`data.bin`), creato al primo avvio
- ⚡ Nessuna dipendenza esterna: solo la libreria standard C e `getopt`

## 📦 Requisiti

- Un compilatore C compatibile con **C11** (`gcc` di default)
- `make`
- Un sistema POSIX con `getopt_long` (Linux, macOS, WSL)

## 🔧 Installazione

```bash
git clone https://github.com/ELIA-2007/cbank.git
cd cbank
make
```

Al termine troverai l'eseguibile `./cbank` nella cartella del progetto.

| Comando      | Descrizione                                        |
| ------------ | -------------------------------------------------- |
| `make`       | Compila il progetto                                |
| `make run`   | Compila ed esegue `cbank`                          |
| `make clean` | Elimina la cartella `build/` e l'eseguibile        |

## 🚀 Utilizzo

```text
cbank [OPZIONE]
```

| Opzione                                   | Descrizione                                                         |
| ----------------------------------------- | ------------------------------------------------------------------- |
| `-h`, `--help`                            | Mostra l'aiuto                                                      |
| `-l`, `--list`                            | Elenca i portafogli                                                 |
| `-b`, `--balance [portafoglio]`           | Mostra il saldo di un portafoglio (senza argomento: tutti + totale) |
| `-n`, `--newaccount <nome> [importo]`     | Crea un portafoglio con un saldo iniziale opzionale (default `0`)   |
| `-d`, `--delete <nome>`                   | Elimina un portafoglio ⚠️ il denaro al suo interno viene perso      |
| `-e`, `--earned <nome> <importo>`         | Aggiunge denaro a un portafoglio                                    |
| `-s`, `--spent <nome> <importo>`          | Rimuove denaro da un portafoglio                                    |
| `-t`, `--transfer <da> <a> <importo>`     | Trasferisce denaro da un portafoglio a un altro                     |
| `-H`, `--history`                         | Storico transazioni *(non ancora implementato)*                     |

### Esempio di sessione

```console
$ ./cbank -n Conto 100
INITIALIZING DATA...
DATA INITIALIZED
$ ./cbank -n Contanti
$ ./cbank -l
Conto
Contanti
$ ./cbank -s Conto 30.5
$ ./cbank -e Contanti 20
$ ./cbank -t Conto Contanti 10
$ ./cbank -b
Conto: 59.50€
Contanti: 30.00€
TOT: 89.50€
$ ./cbank -d Contanti
```

> 💡 **Nota:** l'importo va sempre indicato **dopo** i nomi dei portafogli, e deve essere un numero positivo (usa il punto come separatore decimale, es. `12.50`).

## 🗂️ Struttura del progetto

```text
cbank/
├── include/
│   ├── functions.h   # struct Account, codici di errore e prototipi delle operazioni
│   └── input.h       # gestione degli argomenti da riga di comando
├── src/
│   ├── main.c        # punto di ingresso
│   ├── input.c       # parsing degli argomenti con getopt_long
│   └── functions.c   # logica dei portafogli e lettura/scrittura su file
├── Makefile
└── README.md
```

### Come funziona

- **Modello dati:** ogni portafoglio è una `struct Account` con un nome (max 40 caratteri) e un saldo `float`.
- **Persistenza:** all'avvio `initData()` crea `data.bin` se non esiste. Ogni operazione legge il file, modifica i dati in memoria e li riscrive subito su disco.
- **Parsing:** `input.c` usa `getopt_long` per supportare sia le opzioni brevi (`-s`) sia quelle lunghe (`--spent`).
- **Build:** il Makefile genera automaticamente le dipendenze (`-MMD -MP`) e compila con `-Wall -Wextra -std=c11`.

## ⚠️ Limitazioni note

- Il file `data.bin` viene creato nella **directory da cui lanci il programma**: esegui sempre `cbank` dalla stessa cartella per ritrovare i tuoi dati.
- Massimo **40 portafogli**, con nomi lunghi al massimo **39 caratteri**.
- I saldi usano il tipo `float`: per un uso reale con grandi importi sarebbe preferibile lavorare in centesimi con interi.
- Non c'è ancora un controllo sui nomi duplicati.
- Il file dati è binario e non portabile tra architetture diverse.

## 🛣️ Roadmap

- [ ] Storico delle transazioni (`--history`)
- [ ] Controllo dei nomi duplicati e del limite massimo di portafogli
- [ ] Importi in centesimi (interi) al posto di `float`
- [ ] Percorso configurabile per il file dati (es. `~/.local/share/cbank/`)
- [ ] Esportazione in CSV
- [ ] Test automatici

## 🤝 Contribuire

Idee, segnalazioni e pull request sono benvenute!

1. Fai un fork del repository
2. Crea un branch per la tua modifica (`git checkout -b feature/mia-funzionalita`)
3. Fai commit (`git commit -m "Aggiunge la mia funzionalità"`)
4. Fai push (`git push origin feature/mia-funzionalita`)
5. Apri una Pull Request

## 👤 Autore

Realizzato da [ELIA-2007](https://github.com/ELIA-2007).
