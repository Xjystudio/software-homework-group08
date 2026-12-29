# Git 协作记录

## 1. 仓库信息

- Gitee 主仓库：[xjystudio/software-homework-group08](https://gitee.com/xjystudio/software-homework-group08)
- GitHub 镜像目标：[Xjystudio/software-homework-group08](https://github.com/Xjystudio/software-homework-group08)
- 主分支：`master`

## 2. 六位成员的版本贡献

| 版本 | 负责人 | Gitee 账号 | 提交记录 | 结项归档分支 |
|---|---|---|---|---|
| V1 | 范政昊 | muxi0116 | [`d7f81cb`](https://gitee.com/xjystudio/software-homework-group08/commit/d7f81cb) | `archive/v1-fanzhenghao` |
| V2 | 王晶晶 | Nancy813 | [`d21e300`](https://gitee.com/xjystudio/software-homework-group08/commit/d21e300) | `archive/v2-wangjingjing` |
| V3 | 谢佳宇 | xjystudio | [`46f4b16`](https://gitee.com/xjystudio/software-homework-group08/commit/46f4b16) | `archive/v3-xiejiayu` |
| V4 | 王文力 | thoughts-like-snow | [`82b138a`](https://gitee.com/xjystudio/software-homework-group08/commit/82b138a) | `archive/v4-wangwenli` |
| V5 | 杜子莹 | dmyyy | [`9b8efc0`](https://gitee.com/xjystudio/software-homework-group08/commit/9b8efc0) | `archive/v5-duziying` |
| V6 | 何宗翼 | iloveatt | [`db6a0ed`](https://gitee.com/xjystudio/software-homework-group08/commit/db6a0ed) | `archive/v6-hezongyi` |

每一版直接在上一版基础上增加功能，版本顺序为基础二进制、通用目标进制、任意原进制、正负数和校验、小数转换、交互与精度优化。六条有效提交的账号及内容已逐项核验。

上述 `archive/` 分支在结项材料整理时从已提交的真实版本点创建，用于单独查看各成员对应版本，属于结项归档分支。原六次 C 语言代码提交采用顺序写入 `master` 的方式完成，原始开发阶段未使用个人独立 PR，也未产生对应的个人 PR 合并记录。

## 3. 后续完善记录

| 提交 | 账号 | 内容 |
|---|---|---|
| [`0925dad`](https://gitee.com/xjystudio/software-homework-group08/commit/0925dad) | xjystudio | 统一网页端与 C 程序的转换演示 |
| [`6ee0676`](https://gitee.com/xjystudio/software-homework-group08/commit/6ee0676) | xjystudio | 完善项目 README 与算法使用说明 |

V5 提交时曾出现一个不含文件变化的重复空提交，经人工授权进行历史修正，保留六次实际代码贡献，最终 V6 为 `db6a0ed`。修正前后最终源代码文件树一致。

## 4. 协作方式与核验

- 版本按 V1 → V6 顺序接续，每一版均独立可编译运行。
- V1 增加基础 C 程序和项目文档；V2～V6 主要修改 `main.c` 与 `README.md`。
- 后续网页优化只改动 `index.html`，README 优化独立提交。
- 逐版从远程取得源码，比较与本地已验证版本是否一致，并重新编译测试。
- 分支及公开提交记录可通过 Gitee 仓库 [分支列表](https://gitee.com/xjystudio/software-homework-group08/branches) 和 [提交历史](https://gitee.com/xjystudio/software-homework-group08/commits/master) 复核。

## 5. 结项文档协作

`docs/final-submission` 分支用于整理项目需求与设计、AI 使用日志、测试与 Git 协作记录。相关合并及 GitHub 同步结果以实际远程记录为准。

### 结项协作证据

下图由真实 Git 命令输出整理为可阅读的截图，能够核对六个版本提交以及结项时的归档分支。

![实际提交记录](evidence/git-history.png)

![远程归档分支](evidence/git-branches.png)

## 6. Git 合并冲突处理

跨仓库同步时，GitHub 与 Gitee 的 `index.html` 产生真实内容冲突，合并提交为 `7987787`。完整冲突重现、解决结果、实际命令输出及双父提交历史见 [Git 协作与合并冲突处理记录](git-conflict-resolution.md)。
