# Holdra Szállás (Lunar Lander) - C++ Grafikus Játék

Egy klasszikus, 2D-s fizika-alapú ügyességi játék, amelyben egy űrhajóval kell biztonságosan landolni a véletlenszerűen generált, egyenetlen terepen. A játék C++ nyelven, a `genv` (Graphics Environment) grafikus könyvtár segítségével készült.

![Játékmenet](holdra_szallas.PNG)

## Játékmenet és Funkciók
* **Fizikai szimuláció:** A játék valós időben számolja a gravitációt, az űrhajó dőlésszögéből adódó gyorsulásvektorokat és az üzemanyag-fogyasztást.
* **Procedurális terepgenerálás:** A hegyoldal és a leszállópálya minden indításkor dinamikusan, véletlenszerűen jön létre, garantálva legalább egy sík landolási zónát.
* **Precíz ütközésvizsgálat:** A hajó és a talaj kapcsolatát lineáris interpolációval (függvényértékek közelítése) számolja a rendszer.
* **Véges Állapotgép (State Machine):** Tisztán elkülönített játékállapotok (Menü, Játék, Sikeres landolás, Becsapódás, Kirepülés a pályáról).
* **Nyerési sorozat (Streak):** A játék statikus változókkal követi az egymás utáni sikeres landolásokat és a rekordot.

## Irányítás
* **Felnyíl:** Főhajtómű bekapcsolása (emelkedés, lassítás)
* **Balra/Jobbra nyíl:** Az űrhajó dőlésszögének állítása
* **Space:** Játék indítása / Újraindítás
* **ESC:** Kilépés a programból

## Fejlesztési koncepciók és technológiák
* Matematikai algoritmusok: Trigonometria (szinusztételek a tolóerő és a forgatás kiszámításához).
* Eseményvezérelt programozás (Event-driven loop).
* Objektumorientált megközelítés (Egységbe zárt `Hajo` struktúra belső állapotkezeléssel).
* Memóriatakarékos megvalósítás: Osztályszintű statikus változók és optimalizált képernyőfrissítés.

## Fordítás és futtatás
A projekt sikeres fordításához a `genv` grafikus könyvtár beállítása és linkelése szükséges.
