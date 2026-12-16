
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

test('boot reports the missing element rather than binding an incomplete game', () => {
  const { bootDocument } = require('../game.js');
  assert.throws(
    () => bootDocument({ getElementById: () => null }),
    /Missing Stamp Shift element: startPanel/,
  );
});

test('a host without performance.now measures cue and stamp against the same wall clock', (t) => {
  const { bootDocument, createGame, startPractice, stamp } = require('../game.js');
  const performanceDescriptor = Object.getOwnPropertyDescriptor(globalThis, 'performance');
  Object.defineProperty(globalThis, 'performance', { configurable: true, value: undefined });
  let wallTime = 1700000000000;
  t.mock.method(Date, 'now', () => wallTime);
  const game = createGame();
  let ui;
  try {
    startPractice(game);
    assert.equal(game.expectedAt, wallTime + 820);
    wallTime += 820;
    stamp(game);
    assert.equal(game.lastJudgment, 'Ace');
    const elements = new Map();
    ui = bootDocument({
      getElementById(id) {
        if (!elements.has(id)) elements.set(id, {
          classList: { toggle() {}, add() {}, remove() {} },
          addEventListener(type, callback) { this[type] = callback; },
        });
        return elements.get(id);
      },
      addEventListener() {},
    });
    elements.get('startButton').click();
    assert.equal(ui.expectedAt, wallTime + 820);
    assert.equal(elements.get('cueBubble').textContent, 'ba ba STAMP');
  } finally {
    clearTimeout(game.timer);
    if (ui) clearTimeout(ui.timer);
    if (performanceDescriptor) Object.defineProperty(globalThis, 'performance', performanceDescriptor);
    else Reflect.deleteProperty(globalThis, 'performance');
  }
});
