# nm-network-manager

## Branch Naming Rules
Branches must follow the naming rules of the VRTE process specification. Otherwise they cannot be pushed.

`
feature/vrte-XXXXXX-branch-name
`
or
`
bugfix/vrte-XXXXXX-branch-name
`

`XXXXXX` is the ticket number, the branch is related to. 


## Enable Linkage between Repository and Gitlab
To properly link the repository to ALM, it is **mandatory** to execute the following commands directly after cloning.

```
git config --local init.templateDir git-template
git init
```
Those comments deploy the commit hook, which prepends a tag with the ticketnumber to each commit message.

