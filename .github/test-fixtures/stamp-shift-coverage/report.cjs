const fs=require('node:fs'), path=require('node:path'), {spawnSync}=require('node:child_process');
process.chdir(path.resolve(__dirname,'../../..'));
const tools='';
const {createInstrumenter}=require(tools+'istanbul-lib-instrument');
const {createCoverageMap}=require(tools+'istanbul-lib-coverage');
const ts=require(tools+'typescript');
const stage=fs.mkdtempSync(path.join(require('node:os').tmpdir(),'stamp-coverage-'));
try {
const i=createInstrumenter({parserPlugins:['typescript'],compact:false});
const code=ts.transpileModule(i.instrumentSync(fs.readFileSync('game.ts','utf8'),'game.ts'),{compilerOptions:{target:ts.ScriptTarget.ES2022,module:ts.ModuleKind.None}}).outputText;
fs.writeFileSync(path.join(stage,'game.js'),code);
for(const f of ['index.html','styles.css','playwright.config.js','tests'])fs.cpSync(f,path.join(stage,f),{recursive:true});
fs.symlinkSync(path.resolve('node_modules'),path.join(stage,'node_modules'));
fs.appendFileSync(path.join(stage,'tests/game.test.js'), '\nrequire("node:test").after(()=>require("node:fs").writeFileSync("rules.json",JSON.stringify(globalThis.__coverage__)));');
fs.appendFileSync(path.join(stage,'tests/game.test.js'),fs.readFileSync(path.join(__dirname,'rules.inc'),'utf8'));
fs.appendFileSync(path.join(stage,'tests/browser/stamp-shift.spec.js'),fs.readFileSync(path.join(__dirname,'browser.inc'),'utf8'));
const url='http://127.0.0.1:41742/';
for(const file of fs.readdirSync(path.join(stage,'tests/browser'))){
 const p=path.join(stage,'tests/browser',file);
 let s=fs.readFileSync(p,'utf8').replace(/const gameUrl = .*;/,'const gameUrl = '+JSON.stringify(url)+';');
 s+=`\ntest.beforeEach(async({page})=>{ await page.exposeFunction('saveGoCoverage', data=>require('node:fs').appendFileSync('ui.jsonl',JSON.stringify(data)+'\\n')); await page.addInitScript(()=>window.addEventListener('pagehide',()=>{if(globalThis.__coverage__)void window.saveGoCoverage(globalThis.__coverage__);})); });\ntest.afterEach(async({page})=>{const data=await page.evaluate(()=>globalThis.__coverage__);if(data)require('node:fs').appendFileSync('ui.jsonl',JSON.stringify(data)+'\\n');});`;
 fs.writeFileSync(p,s);
}
fs.appendFileSync(path.join(stage,'playwright.config.js'),`\nmodule.exports.webServer={command:'python3 -m http.server 41742 --bind 127.0.0.1',url:'${url}'};module.exports.workers=1;module.exports.use.launchOptions={chromiumSandbox:process.env.COVERAGE_LOCAL_SANDBOX==="1"};`);
for(const args of [['--test','tests/game.test.js'],['node_modules/@playwright/test/cli.js','test']]){
 const r=spawnSync(process.execPath,args,{cwd:stage,stdio:'inherit'});if(r.status!==0)throw r.error || new Error('Coverage suite failed: ' + args.join(' '));
}
const map=createCoverageMap({'game.ts':i.lastFileCoverage()});
for(const data of fs.readFileSync(path.join(stage,'rules.json'),'utf8').concat('\n',fs.readFileSync(path.join(stage,'ui.jsonl'),'utf8')).trim().split('\n'))map.merge(JSON.parse(data));
if (process.env.COV_REPORT) fs.writeFileSync(path.resolve(process.env.COV_REPORT), JSON.stringify(map.toJSON()));
console.log(JSON.stringify(map.getCoverageSummary().toJSON()));
} finally { fs.rmSync(stage, {recursive:true,force:true}); }
