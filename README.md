# Reti di Calcolatori e Internet

Repository per il corso di **Reti di Calcolatori e Internet**: esercizi, prove fatte a lezione e appunti di C per la programmazione di rete su Linux.

## Indice

- [Struttura](#struttura)
- [Ambiente di lavoro](#ambiente-di-lavoro)
- [Compilare ed eseguire](#compilare-ed-eseguire)
- [Ripasso di C](#ripasso-di-c)
- [Processi: fork e wait](#processi-fork-e-wait)
- [Socket: il minimo indispensabile](#socket-il-minimo-indispensabile)
- [Strumenti utili da terminale](#strumenti-utili-da-terminale)
- [Errori comuni](#errori-comuni)
- [Programmi presenti](#programmi-presenti)

---

## Struttura

```
.
├── Lezioni/
│   └── Prove/
│       ├── test.c    # fork(): creazione di un processo figlio
│       └── test1.c   # fork() + socket TCP: client e server in locale
└── README.md
```

Consiglio: una cartella per lezione o argomento (es. `Lezioni/03-tcp/`), con un file `.c` per ogni esercizio.

## Ambiente di lavoro

Le API di rete usate (socket BSD, `fork`, `unistd.h`) sono **POSIX**: funzionano su Linux e macOS, su Windows serve **WSL**.

```bash
# Fedora
sudo dnf install gcc gdb make
# Debian/Ubuntu
sudo apt install build-essential gdb
```

Strumenti consigliati: `gcc`, `gdb`, `valgrind`, `netcat` (`nc`), `ss`, `tcpdump`/Wireshark.

## Compilare ed eseguire

```bash
cd Lezioni/Prove
gcc -Wall -Wextra -g -o test1 test1.c   # compila
./test1                                  # esegue
```

| Opzione | Significato |
|---|---|
| `-o nome` | nome dell'eseguibile (altrimenti `a.out`) |
| `-Wall -Wextra` | abilita i warning: **leggili sempre** |
| `-g` | informazioni di debug per `gdb` |
| `-fsanitize=address` | rileva accessi di memoria errati a runtime |

Client e server separati si avviano in **due terminali** diversi: prima il server, poi il client.

### Debug

```bash
gdb ./test1          # break main, run, next, step, print var, bt
valgrind ./test1     # memory leak e accessi invalidi
```

---

## Ripasso di C

### Struttura di un programma

```c
#include <stdio.h>

int main(int argc, char *argv[]) {   // argv[0] = nome programma
    printf("Argomenti: %d\n", argc);
    return 0;                         // 0 = successo
}
```

### Tipi principali

| Tipo | Uso tipico | `printf` |
|---|---|---|
| `int` | interi | `%d` |
| `unsigned int` | interi senza segno | `%u` |
| `long` | interi grandi | `%ld` |
| `char` | carattere / byte | `%c` |
| `char *` | stringa | `%s` |
| `double` | numeri reali | `%f` |
| `size_t` / `ssize_t` | dimensioni / byte letti (può essere -1) | `%zu` / `%zd` |
| `pid_t` | PID di un processo | `%d` |
| `uint16_t`, `uint32_t` | interi a dimensione fissa (`<stdint.h>`) | `%u` |

### Puntatori

```c
int x = 10;
int *p = &x;    // p contiene l'indirizzo di x
*p = 20;        // modifica x tramite p → x vale 20
```

Passaggio per riferimento:

```c
void incrementa(int *n) { (*n)++; }
incrementa(&x);
```

### Array e stringhe

Una stringa C è un array di `char` terminato da `'\0'`.

```c
char buf[64] = {0};                 // azzerato
strcpy(buf, "ciao");                // pericoloso se non c'è spazio
snprintf(buf, sizeof(buf), "n=%d", 5);   // preferibile: rispetta la dimensione
strlen(buf);                        // lunghezza senza '\0'
strcmp(a, b) == 0;                  // confronto (non usare ==)
```

> ⚠️ Dati letti da un socket **non** sono terminati da `'\0'`: aggiungilo tu (`buf[n] = '\0'`) e leggi al massimo `sizeof(buf) - 1` byte.

### Struct

```c
struct punto { int x; int y; };

struct punto p = { .x = 1, .y = 2 };
struct punto *pp = &p;
pp->x = 5;            // equivale a (*pp).x
```

Le socket usano molto le struct (`struct sockaddr_in`) e i **cast** tra puntatori di struct: `(struct sockaddr *)&addr`.

### Memoria dinamica

```c
int *v = malloc(n * sizeof(int));
if (v == NULL) { perror("malloc"); exit(1); }
/* ... */
free(v);
```

Ogni `malloc` deve avere il suo `free`; dopo il `free` non usare più il puntatore.

### Gestione degli errori

Le chiamate di sistema restituiscono di solito `-1` in caso di errore e impostano `errno`. `perror` stampa il motivo:

```c
int fd = socket(AF_INET, SOCK_STREAM, 0);
if (fd < 0) {
    perror("socket");      // es. "socket: Permission denied"
    exit(EXIT_FAILURE);
}
```

**Controlla sempre** il valore di ritorno di `socket`, `bind`, `listen`, `accept`, `connect`, `read`, `write`.

### Header usati spesso

| Header | Contenuto |
|---|---|
| `<stdio.h>` | `printf`, `perror`, `fgets` |
| `<stdlib.h>` | `malloc`, `free`, `exit`, `atoi` |
| `<string.h>` | `strlen`, `strcpy`, `memset`, `memcpy` |
| `<unistd.h>` | `fork`, `read`, `write`, `close`, `sleep`, `getpid` |
| `<sys/socket.h>` | `socket`, `bind`, `listen`, `accept`, `connect` |
| `<netinet/in.h>` | `struct sockaddr_in`, `INADDR_ANY` |
| `<arpa/inet.h>` | `htons`, `ntohs`, `inet_pton`, `inet_ntop` |
| `<sys/wait.h>` | `wait`, `waitpid` |
| `<netdb.h>` | `getaddrinfo` (risoluzione nomi DNS) |

---

## Processi: fork e wait

```c
pid_t pid = fork();
if (pid < 0)        { perror("fork"); }
else if (pid == 0)  { /* FIGLIO */ exit(0); }
else                { /* PADRE  */ wait(NULL); }
```

- `fork()` duplica il processo: entrambi continuano dalla riga successiva.
- Restituisce `0` al figlio e il PID del figlio al padre.
- Il padre deve chiamare `wait`/`waitpid`, altrimenti il figlio terminato resta **zombie**.
- Uso tipico in rete: **server concorrente**, un figlio per ogni client accettato.

## Socket: il minimo indispensabile

### Schema TCP

```
      SERVER                       CLIENT
   socket()                     socket()
   bind()
   listen()
   accept()  ◄── connessione ──  connect()
   read()    ◄────  dati  ─────  write()
   write()   ─────  dati  ────►  read()
   close()                      close()
```

UDP (`SOCK_DGRAM`) non ha `listen`/`accept`/`connect`: si usano `sendto` e `recvfrom`.

### Indirizzi

```c
struct sockaddr_in addr;
memset(&addr, 0, sizeof(addr));
addr.sin_family = AF_INET;                 // IPv4
addr.sin_port   = htons(9999);             // porta in network byte order
inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);   // oppure INADDR_ANY nel server
```

**Byte order**: la rete usa big-endian. Converti sempre:

| Funzione | Da → A |
|---|---|
| `htons` / `htonl` | host → network (16 / 32 bit) |
| `ntohs` / `ntohl` | network → host |

### Cose da ricordare

- `read` su TCP può restituire **meno byte** di quelli inviati: TCP è uno stream, non conserva i confini dei messaggi. Leggi in un ciclo.
- `read` che restituisce `0` = il peer ha chiuso la connessione.
- `setsockopt(..., SO_REUSEADDR, ...)` evita l'errore *Address already in use* dopo un riavvio del server.
- Le porte sotto la 1024 richiedono privilegi di root: usa porte alte (es. 5000–60000).

---

## Strumenti utili da terminale

```bash
nc -l 9999                 # server TCP di prova sulla porta 9999
nc 127.0.0.1 9999          # client TCP di prova
nc -u -l 9999              # stessa cosa in UDP
ss -ltnp                   # socket TCP in ascolto e processi associati
ip addr                    # indirizzi IP delle interfacce
ping 8.8.8.8               # raggiungibilità (ICMP)
traceroute google.com      # percorso dei pacchetti
dig google.com             # interrogazione DNS
curl -v http://example.com # richiesta HTTP con header visibili
sudo tcpdump -i lo port 9999 -A   # cattura il traffico locale sulla porta 9999
```

`nc` è utilissimo per testare da solo un client o un server che stai scrivendo.

## Errori comuni

| Sintomo | Causa probabile |
|---|---|
| `Address already in use` | porta occupata o in `TIME_WAIT` → `SO_REUSEADDR` o cambia porta |
| `Connection refused` | server non avviato o porta sbagliata |
| Il server non riceve nulla da un altro PC | firewall, oppure bind su `127.0.0.1` invece di `INADDR_ANY` |
| Caratteri strani dopo il messaggio | manca il terminatore `'\0'` nel buffer |
| Porta "sbagliata" | dimenticato `htons` |
| `Segmentation fault` | puntatore non inizializzato o buffer overflow → `gdb`, `-fsanitize=address` |
| Processi `<defunct>` in `ps` | manca `wait` nel padre |

---

## Programmi presenti

### `Lezioni/Prove/test.c`

Crea un figlio con `fork()`; padre e figlio stampano il proprio PID (l'ordine dell'output può variare).

### `Lezioni/Prove/test1.c`

Client e server TCP nello stesso programma: il padre fa da server sulla porta **9999**, il figlio si connette a `127.0.0.1` e invia `PING da client`.

```
[Server] In attesa su porta 9999...
[Client] Messaggio inviato: "PING da client"
[Server] Ricevuto con successo: "PING da client"
[Test] Connessione completata con successo.
```

## Riferimenti

- Pagine di manuale: `man 2 socket`, `man 7 ip`, `man 7 tcp`, `man 2 fork`
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- Kurose & Ross, *Reti di calcolatori e Internet*
