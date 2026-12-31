// Exercise the bundled script using a small stand-in for the DOM.
const fs=require('fs'),vm=require('vm');
const html=fs.readFileSync(__dirname+'/Play.html','utf8');
const elements={};
function element(){return {style:{setProperty(){}},querySelector(){return {}},setAttribute(){},showModal(){this.open=true},close(){this.open=false;this.onclose()},children:[],classList:{toggle(){}},append(b){this.children.push(b)},replaceChildren(){this.children=[]},focus(){this.onfocus()}}}
for(const [,id] of html.matchAll(/id="(\w+)"/g)) elements[id]=element();
const document={createElement:element,getElementById:id=>elements[id]};
let seed=33;
const math=Object.create(Math);math.random=()=> (seed=seed*16807%2147483647)/2147483647;
vm.runInNewContext(html.split('<script>')[1].split('</script>')[0]+ `
check($('levels').children.length===6)
let runs=0,patterns=new Set();
for(let m=0;m<3;m++)for(let l=0;l<6;l++)for(let trial=0;trial<5;trial++){
 chooseMode(m);$('levels').children[l].onclick();
 check(a.length===levels[l].size**2);
 check(!!lens===(m!==0));
 $('pause').onclick();check($('guide').open);$('resume').onclick();check(pausedAt===null);
 buttons[0].oncontextmenu({preventDefault(){}});buttons[0].onclick();check(!moves);
 document.onkeydown({key:'f'});
 for(let k=1;k<=3;k++)guess(k);
 check(!used.length&&!bonus);
 const first=[0,n-1,n*n-1,n*(n-1),Math.floor(n/2)*(n+1)][trial];
 buttons[first].onclick();check(a[first].open&&!a[first].count&&deducible());
 if(m===2&&l===4)check(a.some(c=>c.change>0));
 if(m){
  patterns.add(lens);
  act(first,false);act(first,false);guess(lens);check(!used.length);
  const other=a.findIndex(c=>c.open&&c.count);act(other,false);check(previous===first&&sample===other);
  const possible=[1,2,3].map(k=>range(a.length).filter(j=>matches(first,j,k)).length);
  check(possible.join()===(trial===4?'4,4,16':'2,1,5'));
  check(reading(first)===range(a.length).filter(j=>matches(first,j,lens)&&a[j].mine).length);
  guess(trial%2?lens:1+lens%3);guess(lens);check(used.length===1&&bonus===(trial%2?300:-150));
 }
 elapsed=22;draw();
 if(m===2&&l){const j=a.findIndex(c=>c.open&&c.count);check(buttons[j].textContent==='·');act(j,false);check(a[j].shown===22)}
 act(a.findIndex(c=>c.mine),false);check(end==='Mine struck');
 $('retry').onclick();act(first,false);scan();let before=moves;scan();check(scans===1&&before===moves);
 for(let i=0;i<n*n&&!end;i++){
  const safe=a.findIndex(c=>!c.open&&!c.mine);act(safe,false)
 }
 check(end==='Field cleared');check(bests[selected+'-'+level+'-assisted']!==undefined);
 check(!Number.isFinite(bests[keyFor(level)]));
 runs++
}
check(patterns.size===3);
console.log(runs+' scripted wins and losses passed across three modes and six levels.');
`,{console,document,window:{scrollTo(){}},performance,setInterval(){},check:require('assert'),Math:math});
