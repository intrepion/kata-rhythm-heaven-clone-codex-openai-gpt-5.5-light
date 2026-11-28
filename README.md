# Stamp Shift

## Play online

[Play Stamp Shift](https://intrepion.github.io/kata-rhythm-heaven-clone-codex-openai-gpt-5.5-light/) — free, playable in your browser.

Stamp Shift is a static browser rhythm microgame inspired by Rhythm Heaven's one-button call-and-response timing. An office worker stamps forms after nonsense vocal cues, then earns a final Rank.

## Play

Open `index.html` directly in a browser, or serve the folder locally:

```sh
python3 -m http.server 8080 --bind 127.0.0.1
```

Controls:

- `Space` to stamp
- Click or tap to stamp

The current slice runs Practice, moves into a Scored Run, shows immediate stamp feedback, and ends on a Rank screen with restart.

## Checks

```sh
npm install
npm test
node --check game.js
npm run browser:test
```

## Playtest Note

MVP verification covers direct `file://` launch, Practice, Scored Run, Rank, restart, and browser console errors through Playwright. A hands-on browser pass should still listen for whether the cue-to-stamp beat feels fair before expanding to more microgames.

## Arcade metadata

See [docs/arcade-metadata.md](docs/arcade-metadata.md) for the game-owned manifest and screenshot provenance.

## TypeScript source

Run `npm ci`, `npm run typecheck`, `npm run build`, and `npm test` when changing the puzzle. Commit emitted `game.js` with their TypeScript sources; Pages uses those JavaScript files directly.
