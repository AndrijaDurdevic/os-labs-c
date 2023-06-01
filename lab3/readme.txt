
Imena pomocnih datoteka ("status.txt", "obradi.txt") te ime cjevovoda ("mreza") unaprijed zadani.
(mkfifo mreza)
Jedna dretva nize nasumicne brojeve u rasponu 1-90 te u slucaju da je broj u rasponu 4-30, mjenja se broj
dretvi koje rade obradu. Radi demonstracije, ostavio sam ispis o pogodenom broju te ispis za potvrdu promjene
broja dretvi obrade. sve mrezna i korisnicka dretve rade isto kao u proslom labosu

pocetni sadrzaji:
status.txt:
1
obradi.txt:
1

primjer programa:
./lab3
Program s PID=124 krenuo s radom
slucajni broj 44.
slucajni broj 7.
Mjenjamo broj aktivnih dretvi na 7.
10
Stali na obradi broja 9, nastavljamo s obradom broj 10.
slucajni broj 21.
Mjenjamo broj aktivnih dretvi na 21.
slucajni broj 2.
slucajni broj 4.
Mjenjamo broj aktivnih dretvi na 4.
1
Stali na obradi broja 55, nastavljamo s obradom broj 1.
slucajni broj 9.
Mjenjamo broj aktivnih dretvi na 9.
slucajni broj 69.
slucajni broj 19.
Mjenjamo broj aktivnih dretvi na 19.
3
Stali na obradi broja 58, nastavljamo s obradom broj 3.
^CPrimio signal SIGINT, prekidam rad  

zavrsni sadrzaji:
status.txt:
0
obradi.txt:
1 4 9 16 1 25 36 49 64 100 121 144 256 576 484 169 400 196 441 625 676 225 529 324 729 289 361 784 841 900 961 1024 1089 1156 1225 1296 1600 1369 1600 1444 1521 1849 1681 1764 1936 2025 2116 2209 2304 2401 2500 2601 2704 2916 2809 3025 3249 1 16 3136 9 4 25 36 49 64 81 100 144 121 169 225 196 256 289 324 441 361 400 484 529 576 625 676 729 784 841 900 961 1024 1089 1156 1225 1296 1444 1369 1444 1600 1521 1681 1764 1849 1936 2025 2116 2209 2304 2401 2401 2500 2601 2704 2916 3025 2809 3136 3249 9 16