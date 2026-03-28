#include "game.hpp"
#include <vector>
/******************************************************************************
 * Tytuł       : ???
 * Autor       : Tomasz Jędrzehczaj
 * Klasa       : 2 PR
 * Data        : 2026-02-26
 * Wersja      : 1.0
 * Opis        : Gra polegająca na przechodzeniu pokoji pokonując przeciwników              
 * Zależności  : C++17 i biblioteka SFML w wersji 3.0.2
 * Kompilacja  : cd build && make (Do kompilacji używam narzędzia make)
 * Uruchomienie: ./main
 * Kontakt     : t.jedrzejczak@zset.leszno.pl
 ******************************************************************************/
int main()
{   
    //Okno i widok
    sf::RenderWindow window(sf::VideoMode({1920,1080}), "Gra");
    sf::View cam = window.getDefaultView();

    //Ograniczenie liczby klatek do 60 w celu poprawnego działania pętli gry
    window.setFramerateLimit(60);

    //Gracz
    Player player("clive2.png");

    //Tekstury przeciwników
    const std::string enemyTexture = "bum.jpg";
    const std::string bossTexture = "boss.jpg";

    //Lista przeciwników
    std::vector<std::unique_ptr<Player>> enemy_list = {};

    //Mapa
    sf::RectangleShape borders(sf::Vector2f(600.f,600.f));
    borders.setOutlineColor(sf::Color::White);
    borders.setFillColor(sf::Color::Black);
    borders.setOutlineThickness(5.f);

    //Czcionka i teksty
    sf::Font um("um.ttf");
    sf::Text hp(um);
    sf::Text win(um);
    sf::Text curRound(um);
    curRound.setPosition({1750,1030});

    //Zmienne odpowiedzialne za poprawne działanie pętli gry
    int bosscount = 0;
    int windur = 0;
    int wait = 0;
    int round = 0;

    //Centrum mapy
    auto center = borders.getGeometricCenter();

    //Ustawienie domyślnej pozycji gracza na środku mapy
    player.getSprite().setPosition(center);

    //Główna pętla gry
    while (window.isOpen()) 
    {
        while (auto event = window.pollEvent()) 
        {   

            //Zamknięcie okna w przypadku wyjścia z programu lub śmierci gracza
            if (event->is<sf::Event::Closed>() || player.health<=0) 
            {
                window.close();
            }
        }

        //Sprawdza czy gracz wygrał
        if(!(enemy_list.size()) && bosscount)
        {   
            window.clear();
            cam.setCenter(win.getPosition());
            std::string mess = "Wygrałeś";
            win.setString(sf::String::fromUtf8(mess.begin(),mess.end()));
            window.draw(win);
        }
        else
        {   

            //Sprawdza czy gracz przeszedł odpowiednią ilośc pokoji aby mógł się pojawić nadzorca
            if (round==3 && !(enemy_list.size()) && !(bosscount))
            {   

                //Sprawdza czy minął czas przerwy jeżeli tak to pojawia się boss
                if(wait>=300)
                {   
                    enemy_list.push_back(std::make_unique<Boss>("boss.jpg"));
                    enemy_list.at(0)->getSprite().setPosition({0,0});
                    bosscount++;
                    wait = 0;
                }
                wait++;
            }

            //Sprawdza czy nie ma przeciwników
            else if(!(enemy_list.size()))
            {   

                //Kolejny pokój
                if(wait==0)
                {
                    round++;
                    upgrade(player);
                    player.getSprite().setPosition(center);
                }
                
                //Sprawdza czy minął czas przerwy jeżeli tak to pojawiają się przeciwnicy
                if(wait>=300)
                {
                    enemy_list = generate(round+3,enemyTexture);
                    wait = 0;
                } 
                else
                {
                    wait++;
                }
            }
            
            //Zmienna odpowiadająca za obecne zdrowie gracza
            auto curHp = std::to_string(player.health);
            
            //Ustawia stringa pokazującego zdrowie gracza
            hp.setString("Zdrowie: "+curHp+"/"+std::to_string(player.max_health));
            
            //Czyści poprzednią klatkę
            window.clear();
            
            //Rysuje gracza i mapę
            window.setView(cam);
            window.draw(borders);
            window.draw(player.getSprite());
            
            //Sprawdza czy gracz nie wychodzi poza mapę
            if (arena(window, borders, player.getSprite()))
            {
                player.wasd(window);
            }
            else
            {
                player.getSprite().setPosition(player.prevpos);
            }
            
            //Sprawdza czy dochodzi do kolizji gracza i przeciwników
            for (auto& bum:enemy_list)
            {
                hitbox(player, player.slash(), *bum, bum->getSprite());
                hitbox(*bum, bum->getSprite(), player, player.getSprite());
            }
            
            //Sprawdza czy przeciwnicy żyją i czy są na terenie mapy
            enemyListControl(enemy_list,window,borders,player.getSprite().getPosition());
            
            //Koncentruje widok wokół gracza
            cam.setCenter(player.getSprite().getPosition());
            window.setView(window.getDefaultView());
            if(enemy_list.size() && enemy_list.at(0)->selfType==2)
            {
                enemy_list.at(0)->bossBar(window);
            }
            
            //Zmienna pokazująca numner pokoju
            std::string room = "Pokój nr. "+std::to_string(round);
            curRound.setString(sf::String::fromUtf8(room.begin(),room.end()));
            
            //Rysowanie zmiennych w oknie
            window.draw(hp);
            window.draw(curRound);
        }
        
        //Wyświetlanie
        window.display();
    }
}