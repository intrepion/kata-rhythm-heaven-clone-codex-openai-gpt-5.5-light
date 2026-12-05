
test('silent play ignores unrelated keys and recovers an unavailable stored rank',async({page})=>{
 await page.clock.install();
 await page.addInitScript(()=>{
   Object.defineProperty(window,'AudioContext',{value:undefined});
   Storage.prototype.getItem=()=>{throw Error('unavailable');};
   Storage.prototype.setItem=()=>{throw Error('unavailable');};
 });
 await page.goto(gameUrl);
 await expect(page.locator('#bestRank')).toHaveText('-');
 await page.getByRole('button',{name:'Start Practice'}).click();
 await page.keyboard.press('KeyA');
 await expect(page.locator('#lastJudgment')).toHaveText('-');
 await page.clock.runFor(820);
 await page.locator('#forms').dispatchEvent('pointerdown');
 await expect(page.locator('#lastJudgment')).toHaveText(/Ace|Good/);
 await page.clock.runFor(40000);
 await expect(page.locator('#rankPanel')).toBeVisible();
 await expect(page.locator('#bestRank')).not.toHaveText('-');
});
