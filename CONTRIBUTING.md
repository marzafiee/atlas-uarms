# Contributing

How we work together on Atlas UARMS.

## Branches

- `main` always builds. Nobody commits to `main` directly except Inez when integrating.
- Each member works on their own branch:

| Member | Branch | Folders you own |
| --- | --- | --- |
| Eyra Inez Anne-Marie Agbenu | `people` | `UARMSCore/people`, `UARMSData/people`, `common`, `db` |
| Suzie | `academics` | `UARMSCore/academics`, `UARMSData/academics` |
| Favour | `records` | `UARMSCore/records`, `UARMSData/records` |

Only edit files in your own folders. If you need a change somewhere else, ask the owner.

## Daily workflow (GitHub Desktop)

1. [ ] Switch to your branch (**Current branch** at the top)
2. [ ] **Branch** > **Update from main**, so you have everyone's latest work
3. [ ] Build (Release, x64) and check it still runs
4. [ ] Make one small change
5. [ ] Format the file: **Ctrl+K**, then **Ctrl+D**
6. [ ] Build again
7. [ ] Commit with a short message that says what you did, for example `Add Course class`
8. [ ] **Push origin**
9. [ ] When a feature works, click **Create Pull Request**. Inez reviews and merges it.

## Rules

- Always build in **Release x64**.
- Never commit `.vs/`, `x64/`, `vcpkg_installed/` or `db.ini`. The `.gitignore` handles this; if you see them in Changes, stop and ask.
- Commit only when the solution builds.
- Adding a file changes the `.vcxproj`. Update from main first, add your files, then commit soon, so project files do not clash.
- Put new files in the matching folder on disk, then use **Show All Files** > **Include In Project**.
- Use the namespaces `uarms` (Core) and `uarms::data` (Data).
- Never put passwords in code. They go in `db.ini`, which stays on your computer.

## Need help?

Send a screenshot of the error (the Error List or Output window) in the group chat.
