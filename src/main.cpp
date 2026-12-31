#include "game.hpp"
#include <SFML/Graphics.hpp>
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <memory>
using namespace sf;
using std::string;
using std::to_string;

int main() try {
    std::vector<Level> levels;
    std::ifstream input("levels.json");
    auto config=nlohmann::json::parse(input);
    for(auto& row:config){
        Level l{row.at("size").get<int>(),row.at("mines").get<int>(),
                row.at("seconds").get<int>(),row.at("rule").get<int>()};
        if(l.n<4 || l.n>20 || l.mines<1 || l.mines>l.n*l.n-9 ||
           l.seconds<0 || l.rule < -1 || l.rule>3) throw std::runtime_error("Invalid level");
        levels.push_back(l);
    }
    if(levels.size()!=6) throw std::runtime_error("Expected six levels");
    Font font;
    bool ready=false;
    for(auto path:{"C:/Windows/Fonts/segoeui.ttf","/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                   "/System/Library/Fonts/Supplemental/Arial.ttf","font.ttf"})
        if(std::ifstream(path) && font.loadFromFile(path)){ready=true;break;}
    if(!ready) throw std::runtime_error("Place a TrueType font named font.ttf beside the executable");
    RenderWindow win(VideoMode(960,680),"Mystery Minesweeper",Style::Titlebar|Style::Close);
    win.setFramerateLimit(60);
    win.setKeyRepeatEnabled(false);
    Color bg(16,17,29),panel(28,30,48),tile(62,66,91),mint(145,245,205),
          white(236,244,249),dim(160,188,199),gold(255,199,100),red(255,109,108);
    auto box=[&](int x,int y,int w,int h,Color color){
        RectangleShape r{Vector2f(float(w),float(h))};r.setPosition(x,y);r.setFillColor(color);win.draw(r);
    };
    auto label=[&](string s,int x,int y,int px,Color color){
        Text t(s,font,px);t.setPosition(x,y);t.setFillColor(color);win.draw(t);
    };
    string names[]={"First steps","Afterimage","Fault line","Echo chamber","Blast zone","Wildcard"};
    string options[]={"","Moving mine","Propagation","Chain reaction","Rotating grid","Delayed flags"};
    std::unique_ptr<Game> game;
    int level=0,cursor=0,step=1;
    std::array<Texture,6> scenes;
    const std::array<Color,6> accents{mint,Color(255,181,213),Color(255,189,131),
        Color(166,198,255),Color(255,149,141),Color(218,176,255)};
    for(int i=0;i<6;++i)
        if(!scenes[i].loadFromFile("assets/"+to_string(i)+".png"))
            throw std::runtime_error("Keep the assets folder beside the executable");
    auto art=[&](int i,int x,int y,int w,int h){
        Sprite sprite(scenes[i]);sprite.setPosition(float(x),float(y));
        sprite.setScale(w/192.f,h/70.f);win.draw(sprite);
    };
    bool paused=false;
    bool capture=false; int shots=0;
    Clock clock;
    auto start=[&](int l){
        level=l;game=std::make_unique<Game>(levels[l]);step=540/levels[l].n;
        cursor=0;paused=false;clock.restart();
    };
    while(win.isOpen()){
        double dt=clock.restart().asSeconds();
        if(game && !paused) game->tick(dt);
        Event e{};
        while(win.pollEvent(e)){
            if(e.type==Event::Closed){win.close();break;}
            if(e.type==Event::LostFocus && game && game->state==State::Playing)paused=true;
            bool key=e.type==Event::KeyPressed,click=e.type==Event::MouseButtonPressed;
            if(!key && !click)continue;
            auto k=key?e.key.code:Keyboard::Unknown;
            int digit=int(k)-int(Keyboard::Num0);
            int x=click?e.mouseButton.x:-1,y=click?e.mouseButton.y:-1;
            if(k==Keyboard::F12){capture=true;continue;}
            if(k==Keyboard::Escape){game.reset();continue;}
            if(!game){
                if(digit>=1 && digit<=6) start(digit-1);
                else if(click)for(int i=0;i<6;++i){
                    int left=34+(i%3)*302,top=145+(i/3)*224;
                    if(x>=left && x<left+286 && y>=top && y<top+205){start(i);break;}
                }
                continue;
            }
            if(game->state==State::Playing && (k==Keyboard::P || (x>=504 && x<579 && y>=23 && y<65))){
                paused=!paused;clock.restart();continue;
            }
            if(paused)continue;
            if(click && e.mouseButton.button!=Mouse::Left && x>=614)continue;
            if(k==Keyboard::R || (x>=614 && x<760 && y>=595 && y<640)){start(level);continue;}
            if(x>=770 && x<922 && y>=595 && y<640){game.reset();continue;}
            Game& g=*game;
            if(g.state!=State::Playing){
                if(g.state==State::Won && level<5 && (k==Keyboard::N || (x>=614 && y>=520 && y<575)))start(level+1);
                continue;
            }
            int n=g.level.n;
            if(k==Keyboard::Left && cursor%n) --cursor;
            if(k==Keyboard::Right && cursor%n<n-1) ++cursor;
            if(k==Keyboard::Up && cursor>=n) cursor-=n;
            if(k==Keyboard::Down && cursor+n<g.size()) cursor+=n;
            if(k==Keyboard::Space)g.reveal(cursor);
            if(k==Keyboard::F)g.flag(cursor);
            if(k==Keyboard::H || (x>=614 && x<922 && y>=551 && y<586))g.scan();
            if(digit>=1 && digit<=5)g.guess(digit);
            if(x>=614 && x<922 && y>=268 && y<488)g.guess(1+(y-268)/44);
            if(x>=32 && y>=100 && x<32+n*step && y<100+n*step){
                cursor=(y-100)/step*n+(x-32)/step;
                if(e.mouseButton.button==Mouse::Right)g.flag(cursor);
                if(e.mouseButton.button==Mouse::Left)g.reveal(cursor);
            }
        }
        if(!win.isOpen()) break;
        win.clear(bg);
        if(!game){
            label("M Y S T E R Y    /    M I N E S W E E P E R",34,23,15,mint);
            label("Choose a field",32,48,38,white);
            label("Clear every safe tile. From field 03, watch for clues to a hidden rule.",34,102,18,dim);
            Vector2i mouse=Mouse::getPosition(win);
            for(int i=0;i<6;++i){
                int x=34+(i%3)*302,y=145+(i/3)*224;
                Level l=levels[i];
                bool hover=mouse.x>=x && mouse.x<x+286 && mouse.y>=y && mouse.y<y+205;
                if(hover)box(x-2,y-2,290,209,accents[i]);
                box(x,y,286,205,panel);art(i,x,y,286,104);
                box(x+10,y+10,38,28,bg);label("0"+to_string(i+1),x+18,y+13,16,white);
                label(names[i],x+14,y+113,24,white);
                label(to_string(l.n)+" x "+to_string(l.n)+"    /    "+to_string(l.mines)+" mines",x+15,y+148,16,dim);
                label(l.seconds?to_string(l.seconds)+" s clues":"Permanent clues",x+15,y+174,15,accents[i]);
            }
            label("Select a field or press 1 - 6. Your first reveal is always safe.",34,616,17,dim);
        } else {
            auto& g=*game;int n=g.level.n;
            Color accent=accents[level];
            label("0"+to_string(level+1)+"   /   "+names[level],32,21,26,accent);
            label("Flags  "+to_string(g.flags)+" / "+to_string(g.level.mines),352,30,17,white);
            if(g.state==State::Playing){box(504,23,75,42,tile);label(paused?"Play":"Pause",517,33,16,white);}
            box(32,72,540,6,tile);
            box(32,72,540*g.opened/(g.size()-g.level.mines),6,accent);
            art(level,614,15,308,68);box(614,15,308,68,Color(9,10,22,166));
            label("Score  "+to_string(g.score())+"       Time  "+to_string(int(g.time))+" s",629,34,19,white);
            for(int i=0;i<g.size();++i){
                auto c=g.cells[i];int x=32+i%n*step,y=100+i/n*step;
                bool pulse=c.pulse>g.time;
                if(i==cursor)box(x-1,y-1,step,step,accent);
                if(!c.open)box(x+1,y+2,step-4,step-2,Color(42,44,69));
                box(x+1,y+1,step-4,step-4,i==g.hit?red:c.changed>g.time?Color(107,82,41):c.open?panel:tile);
                if(!c.open)box(x+1,y+1,step-4,2,Color(255,255,255,42));
                if(c.flag){
                    box(x+step/3,y+step/4,2,step/2,white);
                    box(x+step/3,y+step/4,step/3,step/5,gold);
                    box(x+step/4,y+step*3/4,step/3,2,white);
                    continue;
                }
                string s=c.mine && c.open?"*":c.open && c.count?to_string(g.displayed(i)):"";
                Color ink=c.flag || pulse?gold:c.count==1?Color(113,207,255):c.count==2?mint:c.count==3?Color(255,144,119):Color(210,181,255);
                if(c.open && c.count && !c.mine){
                    ink.a=Uint8(255*g.opacity(i));
                    if(!ink.a){s=".";ink=dim;}
                }
                if(pulse && ink.a)box(x+4,y+step-6,step-10,3,gold);
                if(!s.empty()) label(s,x+step/3,y+step/9,step*55/100,ink);
            }
            label("Arrows move    /    P pauses    /    F12 saves a screenshot",32,649,14,dim);
            bool end=g.state!=State::Playing;
            label(end?(g.state==State::Won?"Field cleared":"Mine struck"):"Field notes",614,94,26,g.hit>=0?red:mint);
            label(g.level.seconds?"Clues fade in "+to_string(g.level.seconds)+" s":"Clues stay visible",614,145,18,dim);
            label(g.tremor>g.time?"A tremor crossed the field.":"Click a dot to recall its clue.",614,174,16,g.tremor>g.time?gold:dim);
            if(g.rule){
                label(end || g.solved?g.behavior().evidence():"Guess the rule   /   "+to_string(g.attempts)+" left",614,220,21,gold);
                for(int i=1;i<=5;++i){
                    int y=268+(i-1)*44;box(614,y,308,39,panel);
                    label(to_string(i)+"    "+options[i],628,y+6,18,g.used[i]?(i==g.rule?mint:red):white);
                }
            }else{
                label("No hidden rule",614,230,21,gold);
                label("Numbers count nearby mines.\nClear all safe tiles to win.\nYour first click is safe.",614,286,18,white);
            }
            label("Space / left click     Reveal\nF / right click            Flag",614,498,16,dim);
            if(!end){box(614,551,308,35,tile);label("Safe scan [H]   -100 pts",630,557,16,white);}
            if(g.state==State::Won && level<5){box(614,520,308,55,mint);label("Next level  [N]",634,531,20,bg);}
            box(614,595,146,45,tile);box(770,595,152,45,tile);
            label("Retry  [R]",635,605,17,white);label("Menu  [Esc]",791,605,17,white);
        }
        if(game && paused){
            box(0,0,960,680,bg);art(level,288,168,384,140);
            label("Game paused",358,332,35,mint);
            label("Press P or select Play to resume.",335,397,18,white);
            box(504,23,75,42,tile);label("Play",522,33,16,white);
        }
        if(capture){
            Texture frame;
            if(frame.create(win.getSize().x,win.getSize().y)){
                frame.update(win);
                string path="field-"+to_string(++shots)+".png";
                while(std::ifstream{path})path="field-"+to_string(++shots)+".png";
                if(frame.copyToImage().saveToFile(path))std::cout<<"Saved "<<path<<std::endl;
            }
            capture=false;
        }
        win.display();
    }
} catch(const std::exception& ex){std::cerr<<ex.what()<<"\n";return 1;}
