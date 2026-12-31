#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <queue>
#include <random>
#include <vector>

struct Level { int n, mines, seconds, rule; };
struct Cell {
    bool mine=false, open=false, flag=false;
    int count=0;
    double shown=0, pulse=0, changed=0;
};
enum class Mode { Classic, Mystery, Expedition };
enum class State { Playing, Won, Lost };
struct Game;
struct HiddenBehavior {
    virtual void onPlayerAction(Game&) const {}
    virtual void onCellRevealed(Game&, int) const {}
    virtual void onTick(Game&) const {}
    virtual const char* evidence() const {return "Stable field";}
    virtual bool assertSolvableAfter(const Game&,int) const {return true;}
    virtual ~HiddenBehavior()=default;
};
struct BehaviorRegistry {static const HiddenBehavior& get(int);};

struct Game {
    Level level;
    std::vector<Cell> cells;
    std::mt19937 rng;
    int rule, tagged=-1, moves=0, opened=0, flags=0, hit=-1;
    int scans=0,last=-1;
    double tremor=0;
    Mode mode;
    int lens=0, sample=-1, previous=-1, prediction=0, bonus=0, shifts=0;
    bool generationFailed=false;
    bool matches(int origin,int j,int pattern) const {
        if(origin<0 || origin>=size()) return false;
        int n=level.n, dx=std::abs(origin%n-j%n), dy=std::abs(origin/n-j/n);
        switch(pattern){
            case 1:return dx+dy==1;
            case 2:return dx==1 && dy==1;
            case 3:return std::max(dx,dy)==2;
            default:return false;
        }
    }
    int reading(int origin) const {
        int total=0;
        for(int j=0;j<size();++j)total+=matches(origin,j,lens)&&cells[j].mine;
        return total;
    }
    void probe(int i){
        if(!lens || i==sample || i<0 || i>=size() || !cells[i].open || state!=State::Playing)return;
        previous=sample;sample=i;
    }
    bool solved=false;

    State state=State::Playing;
    double time=0;
    const HiddenBehavior& behavior() const {return BehaviorRegistry::get(rule);}
    explicit Game(Level l,unsigned seed=std::random_device{}(),Mode selected=Mode::Expedition):
        level(l),cells(l.n*l.n),rng(seed),rule(selected==Mode::Expedition?(l.rule<0?1+int(rng()%3):l.rule):0),mode(selected){
        if(mode!=Mode::Classic) lens=1+int(rng()%3);
        if(mode!=Mode::Expedition)level.seconds=0;
    }
    int size() const {return int(cells.size());}
    std::vector<int> neighbours(int i) const {
        int n=level.n;
        std::vector<int> out;
        for(int y=std::max(0,i/n-1);y<=std::min(n-1,i/n+1);++y)
            for(int x=std::max(0,i%n-1);x<=std::min(n-1,i%n+1);++x)
                if(y*n+x!=i) out.push_back(y*n+x);
        return out;
    }
    void recount(){
        for(int i=0;i<size();++i){
            cells[i].count=0;
            for(int j:neighbours(i)) cells[i].count+=cells[j].mine;
        }
    }
    bool plant(int first){
        auto zone=neighbours(first);
        std::vector<int> choices;
        for(int i=0;i<size();++i)
            if(i!=first && std::find(zone.begin(),zone.end(),i)==zone.end()) choices.push_back(i);
        if(level.mines<1 || level.mines>int(choices.size()))return false;
        // Reject ambiguous starting layouts. Simulate from the protected zero.
        for(int trial=0;trial<256;++trial){
            for(auto& c:cells)c.mine=false;
            std::shuffle(choices.begin(),choices.end(),rng);
            for(int i=0;i<level.mines;++i) cells[choices.at(i)].mine=true;
            tagged=choices[0];
            recount();
            cells[first].open=true;
            bool ok=deducible();
            cells[first].open=false;
            if(ok)return true;
        }
        for(auto& c:cells){c.mine=false;c.count=0;}
        tagged=-1;
        return false;
    }
    void tick(double dt){
        if(moves && state==State::Playing){time+=dt; behavior().onTick(*this);}
    }
    double opacity(int i) const {
        double t=level.seconds;
        return t?std::clamp((t-(time-cells[i].shown))/(0.4*t),0.,1.):1.;
    }
    int displayed(int i) const {
        auto& c=cells[i];
        return c.count; // The pulse is a separate visual marker, never a false number.
    }
    int score() const {
        return 10*opened+bonus-int(time)-100*scans+(state==State::Won?500:0);
    }
    // Simulate elementary deductions without trusting player flags.
    // Only read the number of a cell after deducing it is safe.
    bool deducible() const {
        enum Mark { Unknown, Safe, Mine };
        std::vector<Mark> mark(size(),Unknown);
        int safe=0;
        for(int i=0;i<size();++i) if(cells[i].open){
            mark[i]=Safe; ++safe;
        }
        bool progress=true;
        while(progress){
            progress=false;
            for(int i=0;i<size();++i) if(mark[i]==Safe){
                auto around=neighbours(i);
                int left=cells[i].count, unknown=0;
                for(int j:around){
                    left-=mark[j]==Mine;
                    unknown+=mark[j]==Unknown;
                }
                if(left<0 || left>unknown) return false;
                if(left!=0 && left!=unknown) continue;
                for(int j:around) if(mark[j]==Unknown){
                    mark[j]=left?Mine:Safe;
                    safe+=left==0;
                    progress=true;
                }
            }
        }
        return safe==size()-level.mines;
    }
    void scan(){
        if(!moves || scans || state!=State::Playing) return;
        for(int i=0;i<size();++i) if(!cells[i].open && !cells[i].mine && !cells[i].flag){
            ++scans; reveal(i); return;
        }
    }
    void flag(int i){
        if(i<0 || i>=size() || state!=State::Playing || cells[i].open) return;
        auto& c=cells[i];
        c.flag=!c.flag;
        flags+=c.flag?1:-1;
    }
    bool ready() const {
        return lens && previous>=0 && sample>=0 &&
            (cells[previous].count || cells[sample].count || reading(sample) || reading(previous));
    }
    void guess(int g){
        if(!ready() || prediction || g<1 || g>3 || state!=State::Playing)return;
        prediction=g;
        solved=g==lens;
        bonus=solved?300:-150;
    }
    void reveal(int i){
        if(i<0 || i>=size() || state!=State::Playing || cells[i].flag) return;
        if(cells[i].open){cells[i].shown=time;probe(i);return;}
        if(!moves){generationFailed=!plant(i);if(generationFailed)return;}
        last=i; ++moves;
        if(cells[i].mine){
            hit=i;
            cells[i].open=true;
            behavior().onCellRevealed(*this,i);
            for(auto& c:cells) c.pulse=0;
            state=State::Lost;
            return;
        }
        // Mark on enqueue so each safe cell enters the queue at most once.
        std::queue<int> q;
        auto visit=[&](int j){
            auto& c=cells[j];
            if(c.flag || c.mine || c.open) return;
            c.open=true; c.shown=time; ++opened; q.push(j);
        };
        visit(i);
        while(!q.empty()){
            int j=q.front();q.pop();
            behavior().onCellRevealed(*this,j);
            if(!cells[j].count) for(int k:neighbours(j)) visit(k);
        }
        if(opened==size()-level.mines){state=State::Won;for(auto& c:cells)c.pulse=0;}
        else behavior().onPlayerAction(*this);
    }
};

struct Moving final: HiddenBehavior {
    const char* evidence() const override {return "Moving mine";}
    // A local safety invariant. No future mine may enter the revealed frontier.
    bool assertSolvableAfter(const Game& g,int i) const override {
        auto& c=g.cells[i];
        if(c.mine || c.open || c.flag) return false;
        for(int j:g.neighbours(i)) if(g.cells[j].open) return false;
        return true;
    }
    void onPlayerAction(Game& g) const override {
        if(g.moves%3) return;
        bool visible=false;
        for(int j:g.neighbours(g.tagged))visible|=g.cells[j].open;
        if(!visible)return;
        if(g.cells[g.tagged].flag) return;
        auto options=g.neighbours(g.tagged);
        std::shuffle(options.begin(),options.end(),g.rng);
        for(int i:options) if(assertSolvableAfter(g,i)){
            int old=g.tagged;
            g.cells[old].mine=false; g.cells[i].mine=true; g.tagged=i;
            g.recount();
            if(!g.deducible()){
                g.cells[old].mine=true; g.cells[i].mine=false; g.tagged=old;
                g.recount();
                continue;
            }
            ++g.shifts;g.tremor=g.time+1.5;
            for(int j:g.neighbours(old)) if(g.cells[j].open){
                g.cells[j].shown=g.time; g.cells[j].changed=g.time+1;
            }
            return;
        }
    }
};
struct Propagation final: HiddenBehavior {
    const char* evidence() const override {return "Propagation";}
    void onCellRevealed(Game& g,int i) const override {
        if(g.cells[i].mine || !g.cells[i].count) return;
        for(int j:g.neighbours(i)) if(g.cells[j].open && g.cells[j].count)
            {g.cells[j].pulse=g.time+0.65;g.cells[j].shown=g.time;}
    }
};
struct Chain final: HiddenBehavior {
    const char* evidence() const override {return "Chain reaction";}
    void onPlayerAction(Game& g) const override {
        // Preview the blast geometry without exposing hidden information.
        int n=g.level.n, i=g.last;
        for(int j=0;j<g.size();++j)
            if(std::abs(i/n-j/n)+std::abs(i%n-j%n)==2)
                g.cells[j].changed=g.time+0.85;
    }
    void onCellRevealed(Game& g,int i) const override {
        if(!g.cells[i].mine) return;
        int n=g.level.n;
        for(int j=0;j<g.size();++j){
            auto& c=g.cells[j];
            if(!c.mine && std::abs(i/n-j/n)+std::abs(i%n-j%n)<=2){
                c.open=true; c.shown=g.time; c.changed=g.time+1;
            }
        }
    }
};
inline const HiddenBehavior& BehaviorRegistry::get(int id){
    static HiddenBehavior base;
    static Moving moving;
    static Propagation pulse;
    static Chain chain;
    static const std::array<const HiddenBehavior*,4> rules{&base,&moving,&pulse,&chain};
    return *rules.at(id);
}
