
test('untouched games, empty scores and unavailable best-rank storage',()=>{
 const A=require('../game.js');
 const empty=A.createGame(); A.stamp(empty);
 assert.equal(empty.lastJudgment,'-');
 assert.equal(empty.bestRank,null);
 assert.deepEqual(A.calculateScore([]),{total:0,max:0,percent:0});
 assert.equal(A.createGame({storage:{getItem:()=> 'unknown'}}).bestRank,null);
 assert.equal(A.createGame({storage:{getItem(){throw Error('denied');}}}).bestRank,null);
 assert.equal(A.updateBestRank(null,null,'Almost'),'Almost');
 assert.equal(A.updateBestRank({setItem(){throw Error('denied');}},null,'Solid'),'Solid');
});

test('practice and scored engines run with no audio, and reject duplicate stamps',()=>{
 const A=require('../game.js');
 const g=A.createGame();
 try{
  A.startPractice(g);
  A.stamp(g);
  assert.notEqual(g.lastJudgment,'-');
  assert.deepEqual(g.judgments,[]);
  A.startScoredRun(g);
  A.stamp(g); A.stamp(g);
  assert.equal(g.judgments.length,1);
 }finally{clearTimeout(g.timer);}
});

test('existing suspended audio resumes without creating a second context',()=>{
 const A=require('../game.js'); let resumed=0;
 const audio={context:{state:'suspended',resume(){resumed++;}}};
 assert.equal(A.ensureAudio(audio),audio);
 assert.equal(resumed,1);
 audio.context.state='running';assert.equal(A.ensureAudio(audio),audio);assert.equal(resumed,1);
});
