#include <cmath>
#include <iostream>
#include <ostream>

#include "graphics.hpp"
#include "vector"

using namespace genv;
using namespace std;

// -------------------------- Konstansok ------------------------------------------
const int SCREEN_WIDTH = 800; //Képernyő méret
const int SCREEN_HEIGHT = 600;
static constexpr double GRAVITACIO = 0.02; // Állítható, ha túl neéz vagy könnyű
static constexpr double POWER = 0.15; // Állítható, ha túl nehéz / könnyű
static constexpr double UZEMANYAG = 250;
static constexpr double FORGATASHOZ_HASZNALT_UZEMANYAG = 0.5;
static constexpr double HAJTOMUHOZ_HASZNALT_UZEMANYAG = 1.0;
static constexpr double FORGATAS_SEBESSEGE = 0.1;
static const int HAJO_SIZE = 10; // Hajó mérete, peldanyositasnal is allando mert nem egyedi mezo
static constexpr double LANDOLAS_SEBESSEGE = 1.5; //forditasi idoben dol el az erteke, nem futasidoben mint a sima const
static constexpr double hajo_lab_x = 8.0;
static constexpr double hajo_lab_y = 12.0;

// -------------------------  Állapotkezelés ----------------------------------
enum GameState {
    MENU,
    PLAYING,
    GAME_OVER,
    WIN,
    KIREPULES
};

//Hegy rajzoláshoz pontok összekötéshezt
struct Point {
    double x, y;
};
//--------------------------- Struct -------------------------------
struct Hajo {
private:
    double x; // Hajo pozicioja
    double y; // Hajo pozicioja
    double vizszintes_sebesseg;
    double fuggoleges_sebesseg;
    double szog;
    double fuel;
    bool hajtomu = false;
    static int streak;
    static int max_streak;
public:

    //GETTEREK
    int get_fuel() const { return (int)fuel;} // üzemanyag kiíráshoz
    double get_vy() const { return fuggoleges_sebesseg;} // sebesség kiírásához
    double get_x() const {return x;}
    double get_y() const {return y;}
    int get_streak() const {return streak;}
    int get_max_streak() const {return max_streak;}

    //SETTER
    void set_streak(int s) {
        streak = s;
        if (streak > max_streak) max_streak = streak;
    }

    Hajo() { // Konstruktor
        x = 50.0;
        y = 50.0;
        vizszintes_sebesseg = 1.0;
        fuggoleges_sebesseg = 0.0;
        szog = 0.0;
        fuel = UZEMANYAG;
    }
    void draw() {
        //hajó, a négyzet
        gout << move_to(x, y) << color(255, 255, 255) << box(HAJO_SIZE, HAJO_SIZE);
        double hajo_kozepe_x = x + HAJO_SIZE / 2.0;
        double hajo_kozepe_y = y + HAJO_SIZE / 2.0;


        // forgatás - bal láb (forgatási mátrix alapján)
        double bal_forgatas_x = -hajo_lab_x * cos(szog) - hajo_lab_y * sin(szog);
        double bal_forgatas_y = -hajo_lab_x * sin(szog) + hajo_lab_y * cos(szog);

        // forgatás - bal láb
        double jobb_forgatas_x = hajo_lab_x * cos(szog) - hajo_lab_y * sin(szog);
        double jobb_forgatas_y = hajo_lab_x * sin(szog) + hajo_lab_y * cos(szog);

        // lábak megjelenítése
        gout << color(180, 180, 180);
        gout << move_to(hajo_kozepe_x, hajo_kozepe_y) << line_to(hajo_kozepe_x + bal_forgatas_x, hajo_kozepe_y + bal_forgatas_y);
        gout << move_to(hajo_kozepe_x, hajo_kozepe_y) << line_to(hajo_kozepe_x + jobb_forgatas_x, hajo_kozepe_y + jobb_forgatas_y);

        //hajtómű animáció
        if (hajtomu) {
            gout << color(255, 150, 0);

            int hossz = 15 + rand() % 15;

            double lang_x = hajo_kozepe_x - sin(szog) * hossz;
            double lang_y = hajo_kozepe_y + cos(szog) * hossz;

            gout << move_to(hajo_kozepe_x, hajo_kozepe_y) << line_to(lang_x, lang_y);
            gout << move_to(hajo_kozepe_x-5, hajo_kozepe_y) << line_to(lang_x, lang_y);
            gout << move_to(hajo_kozepe_x+5, hajo_kozepe_y) << line_to(lang_x, lang_y);
            hajtomu = false;
        }


    }
    //------------------------- Gravitáció miatt változtatjuk a sebességét ----------------
    void update() {
        fuggoleges_sebesseg += GRAVITACIO;
        x += vizszintes_sebesseg;
        y += fuggoleges_sebesseg;
    }
    //------------------------------------------ Hajó emelkedése -----------------
    void power() {
        if (fuel > 0) {
            hajtomu = true;
            fuggoleges_sebesseg -= POWER * cos(szog); //Emelkedés forgatás esetén
            vizszintes_sebesseg += POWER * sin(szog);
            fuel -= HAJTOMUHOZ_HASZNALT_UZEMANYAG;
        }

    }

    //------------ Nyil bindelese ----------------------
    void balra_mozgas() {
        if (fuel > 0) {
            szog -= FORGATAS_SEBESSEGE;
            fuel -= FORGATASHOZ_HASZNALT_UZEMANYAG;
        }
    }
    void jobbra_mozgas() {
        if (fuel > 0) {
            szog += FORGATAS_SEBESSEGE;
            fuel -= FORGATASHOZ_HASZNALT_UZEMANYAG;
        }

    }

    //---------------------------------- Ütközés -------------------------
    int utkozes(vector<Point> hegy) {

        double hajo_kozepe_x = x + HAJO_SIZE / 2.0;
        double hajo_kozepe_y = y + HAJO_SIZE / 2.0;


        //lineáris interpoláció
        double bal_x = hajo_kozepe_x + (-hajo_lab_x * cos(szog) - hajo_lab_y * sin(szog));
        double bal_y = hajo_kozepe_y+ (-hajo_lab_x * sin(szog) + hajo_lab_y * cos(szog));

        double jobb_x = hajo_kozepe_x + (hajo_lab_x * cos(szog) - hajo_lab_y * sin(szog));
        double jobb_y = hajo_kozepe_y  + (hajo_lab_x * sin(szog) + hajo_lab_y * cos(szog));

        //ütközés ellenőrzése
        bool bal_igen = false;
        bool jobb_igen = false;
        for (int i = 0; i < hegy.size() - 1; ++i) {
            //bal
            if (bal_x >= hegy[i].x && bal_x <= hegy[i+1].x) {
                double t = (bal_x - hegy[i].x) / (hegy[i+1].x - hegy[i].x);
                double talaj_y = hegy[i].y + t * (hegy[i+1].y - hegy[i].y);
                if (bal_y >= talaj_y) bal_igen = true;
            }

            //jobb
            if (jobb_x >= hegy[i].x && jobb_x <= hegy[i+1].x) {
                double t = (jobb_x - hegy[i].x) / (hegy[i+1].x - hegy[i].x);
                double talaj_y = hegy[i].y + t * (hegy[i+1].y - hegy[i].y);
                if (jobb_y >= talaj_y) jobb_igen = true;
            }

            //feltételek ellenőrzése a győzelemhez
            if (bal_igen || jobb_igen) {
                bool eleg_lassu = abs(fuggoleges_sebesseg) < LANDOLAS_SEBESSEGE && abs(vizszintes_sebesseg) < 1.0;
                bool egyenes_landolas = abs(szog) < 0.25;
                bool egyenes_talaj = (hegy[i].y == hegy[i+1].y);

                if (eleg_lassu && egyenes_landolas && egyenes_talaj) {
                    return 1; // win
                }
                 else {
                    return 2; // gameover
                }

            }
        }
        return 0;
    }

};

void terep_generalas(vector<Point>& hegy) {
    hegy.clear();
    int pontok_szama = 10;
    int szakasz_szelesseg = SCREEN_WIDTH / (pontok_szama - 1);


    int landolasi_hely = 2 + rand() % 5; //landolasi vonal, ne legyen a szelen

    for (int i = 0; i < pontok_szama; ++i) {
        double pont_x = i * szakasz_szelesseg;
        double pont_y;

        if (i == landolasi_hely + 1) { //landolasi hely
            pont_y = hegy[i - 1].y; // FIX LEGYEN LEGALÁBB EGY LANDOLASI HELY
        } else {
            pont_y = 400 + rand() % 180;
        }

        hegy.push_back({pont_x, pont_y});
    }
}

int Hajo::streak = 0; //memoriafoglalashoz kell
int Hajo::max_streak;
int main()
{


    //Hegy vector
    vector<Point> hegy = {
        {0, 500}, {200, 450}, {300, 550}, {500, 550}, {600, 400}, {800, 500}
    };

    //Ablak mérete, timer, state
    GameState state = MENU;
    gout.open(SCREEN_WIDTH, SCREEN_HEIGHT);
    gin.timer(20); // eseménykezelőt futtatja aktivitás nélkül is
    gout << refresh;

    Hajo hajo; // Hajo objektum inicializálása

   //Eséménykezelés
    event ev;
    while(gin >> ev)
    {
        //Kilépés
        if (ev.type == ev_key) {
            if (ev.keycode == key_escape) {
                break;
            }

            //Csak játék közben engedélyezett a billentyűk hasznaáalta
            if (state == PLAYING) {
                // Hajó emelkedése
                if (ev.keycode == key_up) {
                    hajo.power();
                }

                 //Hajó balra és jobbra mozgatása
                if (ev.keycode == key_left) {
                    hajo.balra_mozgas();
                }
                if (ev.keycode == key_right) {
                    hajo.jobbra_mozgas();
                }
            }

            if (ev.keycode == key_space) {
                if (state != PLAYING) {
                    terep_generalas(hegy);
                    hajo = Hajo();
                    state = PLAYING;
                }
            }

        }

        // A futtatott esemény, aktivitás nelkul is
        if (ev.type == ev_timer) {

            //----------------- Képernyő törlés -----------------
            gout << move_to(0,0);
            gout << color(0,0,0);
            gout << box(SCREEN_WIDTH, SCREEN_HEIGHT);

            //Menü
            if (state == MENU) {
                gout << color(255, 255, 255);
                gout << move_to(250, 250) << text("Holdra Szallas");
                gout << move_to(220, 300) << text("Nyomd meg a SPACE-t az inditashoz!");
            }
            else {
                //Csak játék közben engedélyezett a hajo mozgatasa
                if (state == PLAYING) {
                    hajo.update(); //Hajó pozíciója frissítése a gravitáció miatt

                    if (hajo.get_x() < 0 || hajo.get_x() > SCREEN_WIDTH ||
                        hajo.get_y() < 0 || hajo.get_y() > SCREEN_HEIGHT)
                    {
                        state = KIREPULES;
                        hajo.set_streak(0);
                    }

                    //Lezuhanás ellenőrzés
                    int eredmeny = hajo.utkozes(hegy);
                    if (eredmeny == 1) {
                        hajo.set_streak(hajo.get_streak() + 1);
                        state = WIN;
                    }
                    else if (eredmeny == 2) {
                        hajo.set_streak(0);
                        state = GAME_OVER;
                    }
                }


                hajo.draw(); //hajó megjelenítése

                // ---------------  Adatok a játékról -----------
                if (hajo.get_fuel() < 50) {
                    gout << move_to(20, 30) << color(255, 0, 0) <<  text("Uzemanyag: " + to_string(hajo.get_fuel()));
                }
                else {
                    gout << move_to(20, 30) << color(255, 255, 255) << text("Uzemanyag: " + to_string(hajo.get_fuel()));
                }
                gout << move_to(20, 60) << color(255, 255, 255) << text("Sebesseg: " + to_string(hajo.get_vy()));
                gout << move_to(20, 90) << color(255, 255, 255) << text("Streak: " + to_string(hajo.get_streak()));
                gout << move_to(20, 120) << color(255, 255, 255) << text("Rekord: " + to_string(hajo.get_max_streak()));
                //állapot ellenőrzés
                if (state == GAME_OVER) {
                    gout << color(255, 0, 0) << move_to(350, 300) << text("BECSAPODAS! MEGHALTAL!");
                    gout << color(255, 0, 0) << move_to(350, 350) << text("Nyomd meg a SPACE-t, hogy ujra kezdd!");
                }
                if (state == WIN) {
                    gout << color(0, 255, 0) << move_to(350, 300) << text("SIKERES LANDOLAS! GRATULALUNK!");
                    gout << color(0, 255, 0) << move_to(350, 350) << text("Nyomd meg a SPACE-t, hogy folytasd!");
                }
                if (state == KIREPULES) {
                    //Kepernyo torles
                    gout << move_to(0,0);
                    gout << color(0,0,0);
                    gout << box(SCREEN_WIDTH, SCREEN_HEIGHT);


                    gout << color(255, 0, 0) << move_to(350, 300) << text("KIREPULTEL!");
                    gout << color(255, 0, 0) << move_to(350, 350) << text("Nyomd meg a SPACE-t, hogy ujra kezdd!");


                }




            }
            for (int i = 0; i < hegy.size() -1; ++i) {
                if (hegy[i].y == hegy[i+1].y) gout << color(0, 255, 0);
                else gout << color(255, 255, 255);
                gout << move_to(hegy[i].x, hegy[i].y) << line_to(hegy[i+1].x, hegy[i+1].y);
            }



            gout << refresh;
        }
    }
    return 0;
}