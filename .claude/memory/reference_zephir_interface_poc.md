---
name: Zephir Interface POC Repo
description: proof repo verifying poc/interface-flattening in a per-cell Docker matrix on PHP 8.3 and 8.5; pinned to a pushed commit of the fork
type: reference
---

The interface-parents work on [[project-interface-flattening-poc]] is verified by a standalone
repo at `~/Projects/twistersfury/proofs/zephir-interface-poc`, remote
`git@gitlab.com:twistersfury/proofs/zephir-interface-poc.git` (branch `master`). It runs a
matrix of Docker images, one per interface-parents setting and compile environment, on PHP 8.3
and 8.5: `make test-<cell> DOCKER="docker --context rancher-desktop" DOCKER_RUN_FLAGS="--memory 3g"
PHP_VERSION=8.3`. Its composer.json pins `phalcon/zephir` to a commit of
`dev-poc/interface-flattening` on the github.com/twistersfury/zephir fork, so it tests that
pushed commit, not the local checkout: commit and push zephir first, then bump the pin and re-run
the cells. The optional-* cells (drop, absent, internal, mismatch, unlisted) cover `drop` and
`extra.optional-interfaces`.

GitLab requires SSH or a PAT for pushes; plain HTTPS Basic auth is rejected.
