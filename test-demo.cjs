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
for(let l=0;l<6;l++){
 $('levels').children[l].onclick();
 check(a.length===levels[l].size**2)
 $('pause').onclick();check($('guide').open);$('resume').onclick();check(pausedAt===null);
 buttons[0].oncontextmenu({preventDefault(){}});buttons[0].onclick();check(!moves);
 document.onkeydown({key:'f'});buttons[0].onclick();check(a[0].open&&!a[0].count);
 if(rule){guess(5);guess(5);guess(rule);check(solved&&bonus===300)}
 if(l===4)check(a[2].change>0);
 elapsed=22;draw();
 if(l) {let j=a.findIndex(c=>c.open&&c.count);check(buttons[j].textContent==='·');act(j,false);check(a[j].shown===22)}
 act(a.findIndex(c=>c.mine),false);check(end==='Mine struck');
 $('retry').onclick();act(0,false);
 for(let i=0;i<n*n&&!end;i++)scan();
 check(end==='Field cleared');
}
`,{document,window:{scrollTo(){}},performance,setInterval(){},check:require('assert'),Math:math});
console.log('All six demo levels passed simulated controls, loss and assisted win.');
