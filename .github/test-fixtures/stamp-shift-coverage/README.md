# Stamp Shift authored coverage

From the repository root with Node 24 and Python 3:

```sh
npm ci --ignore-scripts
npm ci --prefix .github/test-fixtures/stamp-shift-coverage --ignore-scripts
npm exec -- playwright install --only-shell chromium
node .github/test-fixtures/stamp-shift-coverage/report.cjs
```

Opt-in Istanbul report for all authored runtime TypeScript. Runs the existing
suites and new regression cases; browser suites use headless Chromium over
localhost instead of file URLs. Production files are not touched and CI does
not run this report automatically or enforce a percentage threshold.

For an environment that supports the Chromium sandbox, set
`COVERAGE_LOCAL_SANDBOX=1` to enable it. Set `COV_REPORT` to a file path for
the raw Istanbul map.
