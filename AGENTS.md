# Repository instructions

- Before refactoring existing behavior, write and run passing characterization tests that exercise it; keep them passing throughout the refactor. For new behavior or bug fixes, first add a failing test that demonstrates the desired behavior, then make it pass.
- Include the source commit's short SHA in client build and package names so test builds can be traced to their source. Mark builds with uncommitted changes as dirty.
- Regularly clean up temporary build, transfer, and test artifacts created by the current task after they are no longer needed. Preserve source checkouts, deliverables, and artifacts owned by other work.
