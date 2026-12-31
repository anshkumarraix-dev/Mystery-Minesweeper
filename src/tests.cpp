#include "game.hpp"
#include <iostream>
#define CHECK(x) do {if(!(x)){std::cerr<<"Failure at line "<<__LINE__<<"\n";return 1;}} while(false)
int main(){
    Level levels[]={{9,10,0,0},{12,20,20,0},{12,22,20,1},{14,30,15,2},{16,38,12,3},{18,50,10,-1}};
    int starts=0;
    for(auto l:levels) for(int i=0;i<l.n*l.n;++i){
        Game g(l,i);
        g.flag(i);g.reveal(i);CHECK(!g.moves && g.flags==1);
        g.flag(i);g.reveal(i);CHECK(g.cells[i].open && !g.cells[i].count && g.deducible());
        int mines=0;
        for(int j=0;j<g.size();++j){
            auto c=g.cells[j];mines+=c.mine;
            if(!c.open)continue;
            CHECK(!c.mine);
            int sum=0;
            for(int k:g.neighbours(j)){
                sum+=g.cells[k].mine;
                if(!c.count) CHECK(g.cells[k].open);
            }
            CHECK(sum==c.count);
        }
        CHECK(mines==l.mines);++starts;
    }
    Game f(levels[1],1);f.reveal(0);f.tick(16);
    CHECK(std::abs(f.opacity(0)-0.5)<0.001);
    f.tick(4);CHECK(f.opacity(0)==0);
    f.reveal(0);CHECK(f.moves==1 && f.opacity(0)==1);
    Game m({12,1,20,1},2);
    m.tagged=65;m.cells[65].mine=true;m.cells[64].open=true;m.recount();m.moves=3;
    m.behavior().onPlayerAction(m);
    CHECK(m.tagged!=65 && !m.cells[64].count && m.cells[m.tagged].mine);
    for(int j:m.neighbours(m.tagged)) CHECK(!m.cells[j].open);
    Game p(levels[3],3);
    p.guess(1);CHECK(!p.prediction);
    Game lab(levels[0],12,Mode::Mystery);
    lab.reveal(40);lab.reveal(40);lab.reveal(40);lab.guess(lab.lens);
    CHECK(!lab.prediction);
    auto number=[](const Game& g){
        for(int i=0;i<g.size();++i)if(g.cells[i].open && g.cells[i].count)return i;
        return -1;
    };
    lab.reveal(number(lab));lab.guess(lab.lens);CHECK(lab.solved && lab.bonus==300);
    lab.guess(2);CHECK(lab.bonus==300);
    Game wrong(levels[0],12,Mode::Mystery);
    wrong.reveal(40);wrong.reveal(40);wrong.reveal(number(wrong));
    wrong.guess(1+wrong.lens%3);wrong.guess(wrong.lens);
    CHECK(!wrong.solved && wrong.bonus==-150);
    Game blank(levels[0],12,Mode::Mystery);
    blank.lens=1;blank.cells[0].open=blank.cells[1].open=true;
    blank.probe(0);blank.probe(1);blank.guess(1);CHECK(!blank.prediction);
    blank.cells[9].mine=true;blank.cells[20].mine=true;
    CHECK(blank.reading(0)==1);
    blank.lens=2;CHECK(blank.reading(0)==0);
    blank.lens=3;CHECK(blank.reading(0)==1);
    for(int origin:{0,40})for(int pattern=1;pattern<=3;++pattern){
        int count=0;
        for(int j=0;j<81;++j)count+=lab.matches(origin,j,pattern);
        CHECK(count==(origin==0?(pattern==1?2:pattern==2?1:5):(pattern==3?16:4)));
    }
    Game classic(levels[5],7,Mode::Classic);
    CHECK(!classic.rule && !classic.lens && !classic.level.seconds);
    Game impossible({4,10,0,0});impossible.reveal(5);
    CHECK(impossible.generationFailed && !impossible.moves);
    p.reveal(0);
    bool pulse=false;
    for(auto c:p.cells) pulse|=c.pulse>0;
    CHECK(pulse);p.tick(1);
    for(auto c:p.cells) CHECK(c.pulse<p.time);
    Game c(levels[4],4);c.flag(33);c.moves=1;c.cells[34].mine=c.cells[35].mine=true;
    c.reveal(34);CHECK(c.state==State::Lost && !c.cells[35].open && c.cells[33].flag);
    for(int i=0;i<c.size();++i) CHECK(c.cells[i].open==(i!=35 && std::abs(i/16-2)+std::abs(i%16-2)<=2));
    Game w(levels[0],5,Mode::Classic);w.reveal(0);
    for(int i=0;i<w.size();++i) if(!w.cells[i].mine) w.reveal(i);
    CHECK(w.state==State::Won && w.score()==1210);
    // A 50/50 split must not be certified as deducible.
    Game split({4,1,20,1},19);split.cells[0].open=true;split.cells[1].mine=true;split.recount();
    CHECK(!split.deducible());
    Game blocked({4,1,20,1},19);
    blocked.cells[0].open=true;blocked.cells[15].mine=true;blocked.tagged=15;blocked.moves=3;
    for(int j:blocked.neighbours(15))blocked.cells[j].flag=true;
    blocked.behavior().onPlayerAction(blocked);CHECK(blocked.tagged==15);
    Game eight({4,8,15,2},2);eight.cells[5].count=8;eight.cells[5].pulse=1;
    CHECK(eight.displayed(5)==8);
    int shifts=0;
    for(auto l:levels)for(int seed=0;seed<30;++seed){
        Game g(l,seed);g.scan();CHECK(!g.moves);
        g.reveal(seed%g.size());
        if(g.rule==3)CHECK(g.cells[2].changed>0 || seed!=0);
        for(int step=0;step<g.size() && g.state==State::Playing;++step){
            int old=g.tagged;g.tick(0.1);
            if(!step){
                g.scan();int after=g.moves;g.scan();CHECK(g.scans==1 && g.moves==after);
            }else for(int j=0;j<g.size();++j)if(!g.cells[j].open && !g.cells[j].mine){g.reveal(j);break;}
            if(old!=g.tagged){
                CHECK(g.deducible());++shifts;
                CHECK(!g.cells[old].mine && g.cells[g.tagged].mine);
                for(int k:g.neighbours(g.tagged))CHECK(!g.cells[k].open);
            }
            int count=0,safe=0;
            for(int j=0;j<g.size();++j){
                auto v=g.cells[j];count+=v.mine;safe+=v.open;
                CHECK(!(v.mine && v.open));
                if(old!=g.tagged){
                    int sum=0;
                    for(int k:g.neighbours(j))sum+=g.cells[k].mine;
                    CHECK(v.count==sum);
                }
            }
            CHECK(count==l.mines && safe==g.opened);
        }
        CHECK(g.state==State::Won);
        int final=g.score();g.tick(100);g.scan();g.guess(2);g.flag(1);g.reveal(g.tagged);
        CHECK(g.score()==final && g.state==State::Won);
    }
    CHECK(shifts>0);
    std::cout<<"180 scripted wins, "<<shifts<<" certified relocations.\n";
    std::cout<<starts<<" first clicks and all mechanics checks passed.\n";
}
