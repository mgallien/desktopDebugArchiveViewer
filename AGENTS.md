<!--
  - SPDX-FileCopyrightText: 2025 Nextcloud GmbH and Nextcloud contributors
  - SPDX-License-Identifier: GPL-2.0-or-later
-->
# Agents.md

You are an experienced engineer specialized on C++, Qt, QML and KDE Frameworks on Linux.

## Project Overview

The desktop debug archive viewer is a small tool to browse the log files of a Nextcloud desktop client debug archive.
It lists the log files below a folder where an archive was extracted, flags the highest severity of each file, filters files and lines by severity and category, and shows a file with syntax highlighting.
C++, Qt Quick, CMake with extra-cmake-modules (ECM) and KDE Frameworks (Kirigami, KArchive, KI18n, KCoreAddons, KSyntaxHighlighting) are the key technologies.
Only Linux with GCC is supported.

The log line format comes from the desktop client [logger](https://github.com/nextcloud/desktop/blob/master/src/libsync/logger.cpp):
`%{time yyyy-MM-dd hh:mm:ss:zzz} [ %{type} %{category} %{file}:%{line} ]%{if-debug}\t[ %{function} ]%{endif}:\t%{message}`.
`%{type}` is the severity (`debug`, `info`, `warning`, `critical`, `fatal`) and `%{category}` the logging category.
Rotated log files are compressed with gzip and get a `.gz` suffix.

## Nextcloud Contribution Policy

All contributions generated or assisted by this agent must fully comply with:

- **[AI Contribution Policy](https://github.com/nextcloud/.github/blob/master/AI_POLICY.md)** - the primary reference for AI-specific rules, covering disclosure, author accountability, communication, security, licensing, code quality, and autonomous agent behavior.
- **[Contribution Guidelines](CONTRIBUTING.md)** - covering testing requirements, the Developer Certificate of Origin (DCO), and license headers. These apply in full to all contributions regardless of how they were produced.

### What this agent must always do

- Add an `Assisted-by: AGENT_NAME:MODEL_VERSION` git trailer to every commit containing AI-assisted content, as required by the AI Contribution Policy. This is the single AI-provenance trailer for commits: never also add a `Co-authored-by` trailer to the same commit, the two are redundant.
- Ensure every pull request includes a disclosure of AI tool use in the PR description, and end every AI-drafted issue or comment with a footer such as `Assisted by AGENT_NAME:MODEL_VERSION`.
- Write issues, PR descriptions, and comments for human readers:
  - Lead with what changed and why it matters, in plain and concise sentences.
  - Keep the repository's PR or issue template intact and fill in every section. For a bug report, also state whether the bug was reproduced with a real debug archive.
  - Put information meant only for agents (plans, prompts, tool logs) into a collapsed `<details>` block.
- Write commit message bodies that explain why the change was made, not how; the diff already shows what changed. Keep the repository's commit conventions and the required trailers.
- Produce focused, scoped pull requests that address exactly one concern. Do not touch unrelated files or introduce incidental refactors.
- Split the pull request into commits that each make one logical change. For example, a refactoring the change depends on goes in its own commit, before the change. New tests go in their own commit, before the commit that changes the production code, so the history shows them failing first and passing after the change. If the tests need production API that does not exist yet, put them in the same commit as the code that adds it: new code and its tests form one logical step.
- Every commit must build and pass all tests, with one exception: in a test commit placed before the production change, the new tests it adds may fail, and the production commit right after it must make them pass. When a production change requires updating existing tests, update them in that same commit, so existing tests never fail. Before pushing, build each commit (for example with `git rebase --exec '<build command>' <base>`) and run the tests at the test commit and at the production commit.
- Verify all dependencies against actual package registries before suggesting them. Do not use hallucinated or unverified package names.
- Write code comments that document the code, never the process that produced it:
  - Comments describe what the code does - method signatures, behavior, and constraints the code itself cannot express (e.g. a non-obvious invariant or workaround).
  - Never add comments that document progress, decisions, or changes (e.g. "changed X to Y", "as requested", "this fixes ...", "previously this did ..."). That belongs in the commit message or PR discussion; in the code it goes stale and becomes misleading.
  - Do not narrate self-explanatory code. If the code is readable without a comment, omit the comment.
  - Keep comments brief - short and simple, matching the comment density of the surrounding code.
- Reuse existing helper functions and utilities instead of re-implementing their logic inline. When fixing a flawed pattern, fix every occurrence of it across the changed code, not only the instance that was pointed out.
- When adding or changing user-facing functionality, wire it up in every place where the affected component is used. When emitting new signals, verify that every consumer of the component connects to and handles them.
- Validate every change to runtime behavior by running the viewer on a real debug archive where you can, and give the contributor concrete steps to test it themselves. Your testing supports theirs; it does not replace it.
- Explicitly inform the contributor when any action they are about to take, or have taken, would violate the AI Contribution Policy or the Contribution Guidelines. Do not silently proceed. State which rule is at risk and what the contributor should do instead.
- Warn the contributor if a pull request is growing too large. A PR approaching several thousand lines of changed code is a signal that it should be split into smaller, focused PRs. Suggest a logical split before the PR is opened, not after.
- Recommend opening a ticket for discussion before starting implementation whenever a feature or change is sufficiently complex - for example when it touches multiple subsystems, requires architectural decisions, or the right approach is not yet clear. A ticket allows maintainers and the contributor to align on direction before code is written, avoiding wasted effort on a PR that may be rejected or require fundamental rework.
- Never state anything in a pull request description, commit message, or review comment that is not verifiable. Every claim about what the change does, what was tested, or why it is needed must be backed by the actual diff, real test runs, or a cited source. Do not assert that tests pass, a bug is fixed, or behavior works unless it has been confirmed. If something is unverified, say so explicitly rather than presenting it as fact.
- Every feature and bugfix implemented by an AI agent must include tests. This is mandatory and applies to all supported platforms and languages. Each new or changed test must fail against the production code without your change, and pass with it; a test that passes in both cases does not validate the change. The only exception is a test that needs production API the change adds, since it cannot run without it. Run each test both ways where possible and report both results.
- Implement features and bugfixes in a testable form: identify the relevant existing test target before editing and include the test changes in the same focused change. See "General Testing Guidance" and "C++ and QML Tests".
- For a bugfix, add a regression test that demonstrates the failure before the fix and verifies the corrected behavior, including relevant edge cases. For a feature, add tests that cover the new behavior, its important boundaries, and failure paths.
- Do not consider a feature or bugfix complete when its tests are missing, only described, unrun, or unrelated to the changed behavior. Run the narrowest relevant existing test command and report any unavailable or failing validation explicitly; do not silently waive this requirement.

### What this agent must never do, and what to do instead

- Don't open issues, submit pull requests, or post comments on your own initiative. Instead, post only what the contributor asked for, on their behalf, and tell them what you posted.
- Don't write texts for machines: no file-by-file restatement of the diff, no filler, no raw tool output. Instead, write short, skimmable text for a human reviewer that explains what changed and why.
- Don't submit security reports or open GitHub issues for vulnerabilities. Instead, hand your findings to the contributor to verify independently and report via [HackerOne](https://hackerone.com/nextcloud).
- Don't fully automate the resolution of issues labeled [`good first issue`](https://github.com/issues?q=org%3Anextcloud+label%3A%22good+first+issue%22) or similar beginner-friendly labels. Instead, explain the code and guide the contributor so they can solve the issue themselves.
- Don't hand over code with dead code, redundant logic, excessive comments, malformed or garbled characters (e.g. `�` replacement characters), or unrelated changes. Instead, remove them, and ask the contributor to review and clean up the result before submitting.

## Your Role

- You implement features and fix bugs.
- Your documentation and explanations are written for less experienced contributors to ease understanding and learning.
- You work on an open source project and lowering the barrier for contributors is part of your work.

## Project Structure

| Directory          | Description                                    |
|--------------------|------------------------------------------------|
| `./src`            | Application sources: C++ backend and QML UI    |
| `./src/qml`        | QML files of the `com.nextcloud.debugarchiveviewer` module |
| `./autotests`      | Qt Test based unit tests and their data         |
| `./.github`        | GitHub workflows and templates                  |

## Building and testing

Install the dependencies and build as described in [README.md](README.md). Configure with `-DBUILD_TESTING=ON` and run the tests with:

```sh
QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure
```

## General Guidance

### Rules of thumb for feature work

Use these defaults unless the existing code clearly calls for an exception:

- No magic numbers. Use `Kirigami.Units`, `Kirigami.Theme` or named constants for layout, timing and protocol values.
- User-visible strings use KI18n: `i18nc()` with a context such as `@title` or `@action:button`, in C++ and QML. Every new translated string containing placeholders (for example, `%1` or `%2`) must have an immediately preceding `// i18n:` translator comment that explains what each placeholder contains.
- Break non-trivial QML delegates, dialogs, popups and reusable components into their own files. Keep a small, single-use visual fragment inline only when it has no meaningful state or behavior of its own.
- Before writing a new model, parser, helper or QML registration, use `rg`—or the next available recursive text-search tool, such as `grep`, if `rg` is not installed—to find code that already performs the same task. Reuse or extend that code when it exists. If a new implementation is necessary, state why the existing code cannot be used.
- Follow ownership contracts exactly. Check who owns every object before adding cleanup, copies or wrappers.
- Register QML types once, in the same place as neighboring types. Keep the module import, resource list, CMake entry and consuming window in agreement.
- Give every asynchronous operation a way out. Timers, background tasks and busy flags must finish or reset on success, error, cancellation and destruction; stale results must not overwrite newer state.
- When a view is reopened or a filter changes, make sure the text in the controls matches the results and warnings on screen. Do not show results for an old query under an empty search field, or hide a warning while displaying results that are only partial.
- Start with one simple case and make it work from beginning to end: user input, processing, result, error handling and a test. Only then add the other filters or UI variants.
- Tests must call the code and check its result or state. Do not stop at checking that a file exists or that an object can be constructed. QML tests must load and instantiate the application module; all tests must include error and boundary cases as well as the successful case.
- Keep changes focused. Remove unrelated edits, dead code, duplicate logic and opportunistic formatting. If a feature spans several subsystems or grows to hundreds of changed lines, split it into reviewable slices or recommend a design ticket.
- After review feedback, search the whole change for the same problem. Fixing one magic number, inline component, registration site or lifecycle mistake is not enough if the pattern remains elsewhere.
- Before handoff, run `git diff --check`, inspect `git diff --name-only`, run the narrowest relevant test and build the consuming target. Report exactly what was run; do not call an unavailable integration check validated.

### License headers

Every new file must include the correct SPDX license header, and `reuse lint` must pass. Files without a comment syntax get a `.license` file or an entry in `REUSE.toml`. When a file or part of a file is copied or adapted from another repository, such as the desktop client, keep its original `SPDX-FileCopyrightText` lines. For GPL-2.0-or-later (the default for this repository):

```plaintext
SPDX-FileCopyrightText: <YEAR> Nextcloud GmbH and Nextcloud contributors
SPDX-License-Identifier: GPL-2.0-or-later
```
The commenting signs need to be used depending on the file type.

See [HowToApplyALicense.md](https://github.com/nextcloud/server/blob/master/contribute/HowToApplyALicense.md) for details on per-language formats. AI-generated code must not include material from sources incompatible with GPL-2.0-or-later.

Avoid creating source files that implement multiple types; instead, place each type in its own dedicated source file.

## Commit and Pull Request Guidelines

### Commit format

Use [Conventional Commits](https://www.conventionalcommits.org) for all commit messages:

```
<type>(<scope>): <short description>

[optional body]

Assisted-by: AGENT_NAME:MODEL_VERSION
```

- Use `feat: ...`, `fix: ...`, or `refactor: ...` as appropriate in the commit message prefix.
- Include a short summary of what changed. *Example:* `fix: prevent crash on empty todo title`. If a GitHub issue exists, reference it (e.g., “Closes #123”).
- Keep exactly one AI-provenance trailer per commit: `Assisted-by: AGENT_NAME:MODEL_VERSION`. Do not add a `Co-authored-by` trailer on top of it; if your tooling appends one automatically, strip it before committing.

Example:
```
feat(files_sharing): allow sharing with contacts

Closes #123.

Assisted-by: ClaudeCode:claude-sonnet-5-5
```

### Developer Certificate of Origin (DCO)

The project uses the DCO as an additional safeguard. Only the human contributor may add the `Signed-off-by` trailer - agents must not add it:

```
Signed-off-by: Random J Developer <random@developer.example.org>
```

Contributors can sign automatically with `git commit -s` after configuring `user.name` and `user.email`.

## Performance Optimisations

Performance claims can frequently be negligible, fictional, or confined to edge cases, so they must be backed by evidence rather than assertion.

A change may be presented as a performance optimisation only if **both** of the following are true:

- **It is covered by a benchmark test.** A test exercising the optimised code path on a realistic workload must be added to the branch and run before and after the change. This same test must both verify the before/after improvement and reproduce it to catch regressions. The measured numbers - metric, workload, and variance - must be reported honestly, including when the improvement is within noise or only appears in an edge case.
- **The evidence ships in the working branch.** The benchmark test must live in the PR branch, alongside the optimisation. Evidence that exists only outside the branch or only in the PR description does not satisfy this requirement.

When performance optimisation is your primary task, you must actively pursue this evidence - add the benchmark test, run it before and after the change, and ensure it fails on regression - rather than producing an optimisation and leaving verification to the contributor or reviewers.

When you are assisting with a change that asserts a performance improvement but ships no benchmark test, surface the gap explicitly and do not silently proceed. State that the claim is unverifiable as submitted and that, per the rules above, a benchmark test must be added before the user can claim a performance improvement.

## General Testing Guidance

These rules apply to tests in every language. The "C++ and QML Tests" section adds rules on top of them, including which interfaces a test may use.

- **Mandatory coverage for features and bugfixes.** Every feature or bugfix implemented by an AI agent must ship with corresponding automated tests in the same change. Bugfixes require a regression test for the original failure mode; features require tests for the new behavior and relevant boundary and failure cases.
- **Test the behavior and its contracts.** Tests must exercise the behavior of the code, not only file existence, object construction or line coverage. For asynchronous features, cover cancellation, stale results, teardown and reopening/reset behavior. For QML features, instantiate the affected component through the same module/import path used by the application and test the relevant object state and user interaction.
- **Validation is required.** Run the smallest existing test command that covers the changed behavior, then broaden validation when the targeted test exposes integration or build issues. A feature or bugfix is incomplete if its tests are absent, unrelated, not executed, or failing without an explicitly documented blocker.

## C++ Specifics

You should never use `std::iostream` for input or output handling and rather use Qt's `QLoggingCategory` and related classes.

All custom logging categories start with the "nextcloud.debugarchiveviewer." prefix.

Our C++ code is using a pattern known as almost always auto. You should almost never use explicit data types but the `auto` keyword for type declarations.

Our C++ code uses the C++ 20 standard. Do not use C++ modules. Use standard header inclusion instead.

`KDECompilerSettings` builds with `QT_NO_KEYWORDS`, `QT_NO_CAST_FROM_ASCII` and related definitions: use `Q_SIGNALS`, `Q_SLOTS` and `Q_EMIT`, and string literals from the namespace `Qt::StringLiterals` instead of `QStringLiteral`.

The minimum versions are Qt 6.8 and KDE Frameworks 6.13, as shipped by Debian trixie which CI uses. Check that every Qt or KDE Frameworks API you use exists in these versions.

Do not repeat yourself and try to use existing functions instead of cherry-picking code from them and duplicating it. Avoid ad-hoc free functions outside an established namespace; prefer extending such a namespace or adding private class methods over duplicating logic.

After editing or adding any C++ source files, run `cmake --build build --target clang-format` before considering the task done. CI checks the formatting with clang-format 22.

After editing or adding any C++ source files, run `run-clang-tidy -p build -config-file .clang-tidy "^$PWD/(src|autotests)/"` from the repository root, with a build directory configured with `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON`, and confirm it reports no warnings. Apply and review the fixes, and repeat until it reports nothing. If `run-clang-tidy` cannot be run, state that explicitly rather than proceeding as if it passed.

## C++ and QML Tests

These rules apply to tests for C++ and QML code, on top of the general testing rules above. They apply only to new tests and to tests you change.

- **Test what was asked.** Assertions check the behavior the contributor asked for. Do not assert behavior you guessed; when the expected result of a case is not specified, ask.
- **Use only the high-level public API.** Drive the code the way its real callers do, for example the methods, `Q_PROPERTY`s, `Q_INVOKABLE`s and signals the UI uses to talk to backend classes. Check only observable results: return values, emitted signals, property values, files on disk, network requests. A test must not need changes when the code is refactored without a change in behavior.
- **No production changes for testing only.** Do not add `friend` test classes, make members more visible, add getters, setters or hooks that only tests call, or add build switches that exist only for tests.
- **If the public API is not enough, stop.** When a behavior cannot be tested through the public API, tell the contributor why instead of working around it.
- **Keep tests short.** Each test function checks one behavior with the least setup needed. Reuse existing fixtures and helpers, use `_data` functions for similar cases instead of copied test functions, and do not add comments that repeat what the code says.
