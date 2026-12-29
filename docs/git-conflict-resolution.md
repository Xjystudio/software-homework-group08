# Git 协作与合并冲突处理记录

## 1. 协作背景

本项目六位成员按 V1 至 V6 顺序在主分支提交代码，分别增加十进制转二进制、任意目标进制、任意原进制解析、符号与校验、小数、单步演示与精度优化功能。各版均从上一版继续开发，原开发阶段没有个人 PR。六个版本归档分支用于复核各自的真实提交。

完整成员、提交号与分支对应关系见 [Git 协作记录](git-collaboration.md)。

## 2. 跨仓库同步中发生的真实冲突

| 项目 | 记录 |
|---|---|
| 冲突时间 | 2026 年 12 月 24 日 22:40（北京时间附近） |
| 处理人员 | 谢佳宇（账号本人授权，AI 辅助 Git 操作与验证） |
| 合并目标 | GitHub 的原有 `master`，提交 `3f2f355` |
| 合并来源 | Gitee 的项目版本 `6ee0676` |
| 冲突文件 | `index.html` |
| 冲突类型 | 双方修改同一文件内容（content conflict） |
| 解决后提交 | `7987787f1b45bc27b8225a715a9eecf3ea5d28e8` |

GitHub 曾从 Gitee 导入项目，后续两边分别更新了网页。Git 合并时，在 CSS 样式、步骤演示函数及网页事件处理区域出现无法自动合并的修改。原 GitHub 网页仍使用较早的转换展示逻辑，Gitee 版本已完成与 C 程序的算法及演示流程统一。

通过重新计算该合并提交的两个父提交，可以复现实际冲突。以下命令使用真实历史，不需要修改工作区：

```bash
git merge-tree --write-tree 7987787^1 7987787^2
git show --remerge-diff 7987787 -- index.html
```

Git 输出 `CONFLICT (content): Merge conflict in index.html`，退出状态为 1。三个索引阶段分别对应共同祖先、GitHub 父提交和 Gitee 父提交。

![真实冲突重现命令输出](evidence/git-conflict/01-replay.png)

## 3. 冲突解决思路与核验

处理时比较双方已有版本，选择保留包含完整转换算法、全模式与单步模式、输入校验、小数精度控制等功能的 Gitee 网页文件，形成有两个父提交的实际合并提交 `7987787`。这样保留了双方历史。

历史重放差异见 [remerge-diff.patch](evidence/git-conflict/remerge-diff.patch)。该差异由 Git 根据原始合并提交生成，能够显示被解决的冲突标记以及最终选择的内容。记录的验证命令为：

```bash
git rev-parse 7987787:index.html 7987787^2:index.html 7987787^1:index.html
git diff --exit-code 7987787^2 7987787 -- index.html
git diff --exit-code 7987787^2 7987787 --stat
```

合并结果的 `index.html` 对象号为 `69a92d9553ffb1803fbf314c6fcb292db272f72a`，与 Gitee 父提交一致，两次差异比较退出状态均为 0。整个合并树与当时 Gitee 项目版本一致，代码和文档正常保留。

![冲突处理结果和文件对象对比](evidence/git-conflict/02-resolution.png)

## 4. 结项文档的分支协作

结项文档分支 `docs/final-submission` 增加需求与设计文档、Git 协作记录、AI 使用日志、测试记录以及运行截图，共有两个实际提交 `c142b6b` 和 `1ca9c9c`。与主分支合并后形成 `c54f830`。

对这次合并的两个父提交重放时，Git 成功自动合并且退出状态为 0，生成的树对象与原合并结果一致。该次合并没有内容冲突。

![实际分支与双父提交历史](evidence/git-conflict/03-history.png)

![结项文档合并重放核验](evidence/git-conflict/04-docs-merge.png)

## 5. 复核方法

提交材料中的 Git 仓库归档保留六个版本、结项文档分支和 GitHub 同步合并历史。可在本地解包查阅：

```bash
git clone Git仓库归档.bundle group08-review
cd group08-review
git show -s --format="%h %p %s" 7987787 c54f830
git merge-tree --write-tree 7987787^1 7987787^2
git show --remerge-diff 7987787 -- index.html
```

本页图片由实际 Git 命令输出整理绘制，原始文本同时存放在 [evidence/git-conflict/](evidence/git-conflict/) 中，供验收核对。

PR 与分支记录以远程仓库实际内容为准。本项目原六次代码采用主分支顺序提交，个人 PR 与线上个人分支合并记录未产生。
