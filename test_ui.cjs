const {chromium}=require('playwright');
const assert=require('node:assert/strict');
const {pathToFileURL}=require('node:url');
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true});
 try {
 const p=await browser.newPage({viewport:{width:1360,height:940}});
 const errors=[];
 p.on('pageerror',e=>errors.push(String(e)));
 await p.addInitScript(()=>{window.showSaveFilePicker=async()=>({name:'chart.tsv',createWritable:async()=>({write:async blob=>window.output=await blob.text(),close:async()=>{}})})});
 await p.goto(pathToFileURL(process.cwd()+'/Designer.html').href);
 assert.equal(await p.locator('#rows div').count(),4);
 await p.screenshot({path:'designer.png',fullPage:true});
 for(let i=0;i<5;i++){
 await p.locator('nav button').nth(i).click();
 assert.ok(await p.locator('svg text').count()>=4);
 }
 await p.locator('#rows input').nth(1).fill('-12');
 assert.ok(await p.locator('#save').isDisabled());
 await p.click('#undo');
 await p.selectOption('#lang','EN');
 await p.fill('#slice_gap','4');
 await p.fill('#extrusion','48');
 await p.fill('#label_z','9');
 await p.fill('#inner_ratio','0.7');
 await p.screenshot({path:'designer-en.png',fullPage:true});
 const [download]=await Promise.all([p.waitForEvent('download'),p.click('#preset')]);
 const preset=JSON.parse(require('node:fs').readFileSync(await download.path(),'utf8'));
 assert.equal(preset.style,'RING');
 assert.equal(preset.inner_ratio,0.7);
 assert.equal(preset.extrusion,48);
 assert.equal(preset.label_z,9);
 assert.equal(preset.slice_gap,4);
 assert.equal(preset.palette.length,5);
 await p.click('#sort');
 await p.click('#save');
 await p.waitForFunction(()=>window.output!==undefined,null,{timeout:3000});
 assert.match(await p.evaluate(()=>window.output),/Paris\t72.00\nLille/);
 await p.setInputFiles('#file','demo.csv');
 await p.waitForFunction(()=>document.querySelectorAll('#rows input')[2].value==='Lyon');
 await p.click('#add');
 assert.equal(await p.locator('#rows div').count(),5);
 await p.locator('#rows button').last().click();
 await p.setViewportSize({width:390,height:844});
 assert.ok(await p.evaluate(()=>document.documentElement.scrollWidth<=390));
 assert.deepEqual(errors,[]);
 console.log('Interface vérifiée / Interface passed');
 }finally{await browser.close()}
})().catch(err=>{console.error(err);process.exitCode=1});
