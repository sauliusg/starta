---
name: svn-versioning
description: Use this skill when doing version control with Subverion for a project.
---

# Project instructions

## Version control

This project is maintained using Apache Subversion (SVN), not Git.

- Use `svn status` to inspect working-copy changes.
- Use `svn diff` to examine modifications.
- Use `svn log` to inspect project history.
- Use `svn info` to inspect repository information.
- Do not use Git commands.
- Do not assume that this directory is a Git repository.
- Do not run `svn revert`, `svn update`, or `svn commit`
  unless explicitly instructed.
- Before finishing a task, inspect `svn diff` and
  summarize all modifications.
- Never commit changes unless explicitly requested.

## Development workflow

Preserve existing project conventions and avoid
unnecessary modifications to unrelated files.
