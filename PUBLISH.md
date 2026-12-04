# Local GitHub publication instructions

Release: v1.0.0. These steps are for the repository owner. No public remote, signed commit, signed tag, or DOI was created during packaging.

1. Extract the ZIP and open a terminal in the extracted directory. Verify `sha256sum -c SHA256SUMS` and run `python3 tests/test_laws.py`. The PDF and original results are already included.
2. Create an empty GitHub repository (suggested name `Gilbreath-Compensation`), without auto-generated README or license; keep it private until ready to publish. Use the actual repository URL supplied by GitHub.
3. Configure your own Git identity and signing key on your computer. Never disclose a private key, passphrase or access token. Review `git status` and staged changes before committing.

```sh
git init -b main
git add .
git diff --cached --stat
git commit -S -m "VIC-TORI: diagonal compensation laws v1.0.0"
git tag -s v1.0.0 -m "VIC-TORI Research v1.0.0"
git verify-commit HEAD
git verify-tag v1.0.0
```

For SSH signing, configure Git's SSH signing format and trusted signers file locally first; for GPG, configure the owner's signing key. Do not silently substitute an unsigned commit for a requested signed one. The commands above require a configured signing setup.

4. Only when you explicitly decide to publish, add your actual GitHub remote and push `main` and `v1.0.0`. Create a GitHub Release from the tag and attach the PDF and (optionally) the release ZIP with its separate SHA-256 checksum. A signed commit and tag are not the same as a DOI. Archive the published version with Zenodo afterward if desired.

Suggested repository description: Exact direct and inverse laws of diagonal compensation; finite structural certification for consecutive-prime diagonals through 10^9. VIC·TORI Research.

Suggested release notes: Version 1.0.0 presents two proven conditional mathematical laws, full-diagonal verification through 30 million and prefix certification through one billion. Includes LaTeX/PDF, public verification source, tests, archived checkpoints and a result-level AG discovery account. The unrestricted Gilbreath conjecture remains open.
