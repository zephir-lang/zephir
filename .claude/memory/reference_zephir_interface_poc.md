---
name: Zephir Interface POC Repo
description: Proof repo verifying the poc/interface-flattening branch in two Docker runtime modes
type: reference
---

The flattening on [[project-interface-flattening-poc]] is verified by a standalone repo at
`~/Projects/twistersfury.net/zephir-interface-flattening-poc`, remote
`git@gitlab.com:twistersfury/proofs/zephir-interface-poc.git` (branch `master`). It compiles
`Poc\Logger extends \Psr\Log\LoggerInterface` against the branch and runs Codeception in two
Docker images: `with-psr-ext` (php-psr loaded) and `without-psr-ext` (`psr/log` Composer
package only). Its composer.json pulls `phalcon/zephir: dev-poc/interface-flattening` from
the github.com/twistersfury/zephir fork, so it tests whatever that branch holds on the
remote, not the local checkout. Two of its tests are deliberate canaries that fail in each
mode.

GitLab requires SSH or a PAT for pushes; plain HTTPS Basic auth is rejected.
