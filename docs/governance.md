# Governance

How decisions are made for the light player and [BleOTA](https://github.com/AuroraSyncLabs/BleOTA),
written from how we work today.

## Maintainers

Julien ROIRON (lead), Quentin FILLIAERT and Valentin RAPP maintain the light player
(see the [README](../README.md#maintainers)). Julien ROIRON maintains BleOTA, and the two others review its
pull requests.

## Who validates a contribution

A pull request is merged when:

1. it meets the acceptance rules of its contributing guide ([light player](../CONTRIBUTING.md#scope-of-contributions),
   [BleOTA](https://github.com/AuroraSyncLabs/BleOTA/blob/main/CONTRIBUTING.md#scope-of-contributions)),
2. one of the people above, other than its author, approves it,
3. CI is green.

Branch protection enforces the approval on both repositories, and CI on the light player.
A maintainer then merges it: the author, when they are one.

## Disagreements

1. The disagreement is discussed in the issue or the pull request, each side giving its reasons in writing.
2. Without agreement, the lead decides and writes the reason in the thread.

A declined contribution always gets a written reason.

## New versions

A maintainer decides when to release. A release groups the changes merged since the previous one,
and its number follows [Semantic Versioning](https://semver.org/): a breaking change bumps the major version.

Only the component directory is published (`aurorasync_light_player/`, `ble_ota/`): changes to the rest of
the repository, such as `docs/` or CI, never need a release. The steps are in the contributing guides
([light player](../CONTRIBUTING.md#releases), [BleOTA](https://github.com/AuroraSyncLabs/BleOTA/blob/main/CONTRIBUTING.md#releases)).
