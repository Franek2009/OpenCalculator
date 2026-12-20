# v1.1.0 release checklist — not yet released

## Completed evidence

- [x] PR #5 UI review approved; user reports successful build, install and launch
  on physical Arch Linux. No broader manual coverage is inferred from that report.
- [x] Repository renamed; prior v1.0.0 tag, release assets and redirects checked.
- [x] User reports completing the Windows and remaining desktop manual test
  groups discussed before this review; individual test results were not supplied.
- [x] CI and Package passed for commit `0432b3e5c62d8f09b16d74e2af3f0bded0be7d6d`,
  including clean Arch, Windows, Qt sources and non-publishing release assembly.
  Reconfirm for the eventual tagged commit.
- [x] On 2026-12-20, the generated source archive for `0432b3e` passed
  PKGBUILD SHA-256 validation and a local Arch package build with 113/113 CTest
  entries passing. Within the Qt UI test, the platform did not support changing
  the actual system color scheme, so that subtest was skipped after its signal
  handler was checked. Package metadata and a non-installed offscreen launch
  were checked; this is not a test of future tagged release artifacts.

## Before authorization

- [ ] Confirm CI and Package on the exact commit eventually selected for the tag.
- [ ] Review draft `RELEASE_NOTES_v1.1.0.md`, version, supported platforms,
  artifact names and checksums, logo attribution and Qt corresponding sources.
- [x] Release workflow stages the versioned release notes, verifies their SHA-256,
  and uses the staged file when creating a release. Existing releases are not
  edited by a rerun.
- [ ] Validate the generated release PKGBUILD and source artifact for the exact
  tagged commit; repeat clean-host checks with final assets. Review unsigned
  Windows warning.
- [ ] Obtain explicit authorization to create and push tag `v1.1.0`. A matching
  tag push triggers automatic publication; manual workflow dispatch does not.
- [ ] After authorized publication, verify assets, checksums, notes and download
  paths; retain the original v1.0.0 release.
