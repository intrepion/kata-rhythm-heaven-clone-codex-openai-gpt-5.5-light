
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

test('existing best rank survives a lower score and a page reload', async ({ page }) => {
  await page.clock.install();
  await page.addInitScript(() => {
    Object.defineProperty(window, 'AudioContext', { value: undefined });
    // Seed only the first load; the reload must use whatever the game persisted.
    if (!sessionStorage.getItem('seeded')) {
      localStorage.setItem('stamp-shift-best-rank', 'Superb');
      sessionStorage.setItem('seeded', '1');
    }
  });
  await page.goto(gameUrl);
  await expect(page.locator('#bestRank')).toHaveText('Superb');
  await page.getByRole('button', { name: 'Start Practice' }).click();
  await page.clock.runFor(40000);
  await expect(page.locator('#rankTitle')).toHaveText('Try Again');
  await expect(page.locator('#rankSummary')).toContainText('Weighted Score: 0%. Best Rank: Superb.');
  await page.reload();
  await expect(page.locator('#modeLabel')).toHaveText('Ready');
  await expect(page.locator('#bestRank')).toHaveText('Superb');
});
