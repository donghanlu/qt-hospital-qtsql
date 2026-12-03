# 实验三 GitHub 上传流程（照抄即可）

> 项目目录：`D:\QtProjects\HospitalDB`（**纯英文路径**，避免中文路径导致 Qt 编译报错）
> 仓库名建议：`qt-hospital-qtsql`
> 前提：已装 Git；本机 Git 已配好 `user.name` / `user.email`（本次实测已配置）。

---

## 0. 先记住一条铁律

**先在网页建空仓库，再本地 push。** 之前实验二踩过的坑：仓库没建就 push，报 `Repository not found`。本次务必按下面顺序来。

---

## 1. 网页建空仓库（2 分钟）

1. 打开 `https://github.com/new`（点右上角 `+` → New repository）。
2. Repository name 填：`qt-hospital-qtsql`
3. Owner 保持你自己的账号。
4. 选 **Public**（要放截图链接、老师要能看，Private 外链会 404）。
5. Description 可填 `Qt 实验三 医院诊疗系统 QtSQL + Model/View`。
6. **三个勾一个都别勾**：`Add a README file`、`Add .gitignore`、`Choose a license`（本地都有，勾了 push 会被拒）。
7. 点 **Create repository**，页面出现 "Quick setup" 即成功。

## 2. 本地准备与首次推送

打开 **Git Bash**（开始菜单搜 Git Bash），逐条输入：

```bash
cd /d/QtProjects/HospitalDB
git config --global core.quotepath false
git init
git add -A
git status --short
git commit -m "chore: 初始化 QtSQL 工程骨架"
git branch -M main
git remote add origin https://github.com/你的用户名/qt-hospital-qtsql.git
git push -u origin main
```

**逐条说明**：

| 命令 | 应该看到什么 | 没看到怎么办 |
|---|---|---|
| `cd /d/QtProjects/HospitalDB` | 提示符变成 `MINGW64:/d/QtProjects/HospitalDB` | 用 `cd "D:/QtProjects/HospitalDB"`（Git Bash 两种写法都行） |
| `git init` | `Initialized empty Git repository ...` | — |
| `git add -A` | 无输出 | — |
| `git status --short` | 一批 `A ` 开头的文件，**没有** `build/`、`*.o`、`*.exe`、`hospital.db` | 有则检查 `.gitignore` |
| `git commit -m ...` | `X files changed, Y insertions(+)` | 报 `Author identity unknown` 则执行 `git config --global user.name "你的名字"` 和 `git config --global user.email "你的邮箱"` |
| `git branch -M main` | 无输出 | — |
| `git remote add origin ...` | 无输出 | 报 `remote origin already exists` 则用 `git remote set-url origin 新地址` |
| `git push -u origin main` | 首次弹 Git Credential Manager：选 **Sign in with your browser** 授权，或用户名填 GitHub 账号、**密码栏粘 Personal Access Token**（不是登录密码） | 报 404 说明第 1 步仓库没建或名字写错；报 403 说明 Token 权限不够（要勾 `repo`） |

> 如果还没生成 Token：GitHub → 头像 → Settings → Developer settings → Personal access tokens → Tokens (classic) → Generate new token → 只勾 `repo` → 生成后**立刻复制保存**（只显示一次）。

## 3. 按实验步骤分次提交（得分点：提交历史）

老师要的是**提交历史**，不要一次 push 完。下面方案从空仓库开始按顺序执行（若已按第 2 节做了初始提交，就从第 2 条开始）：

```bash
cd /d/QtProjects/HospitalDB

# 1) 工程骨架
git add HospitalDB.pro main.cpp .gitignore
git commit -m "chore: 初始化 QtSQL 工程骨架"

# 2) 数据库模块（对应步骤 5.1 / 5.4）
git add database.h database.cpp
git commit -m "feat(5.1,5.4): SQLite 连接与 Patient/User 建表"

# 3) 主窗口与登录（对应步骤 5.2 / 5.3 / 5.5）
git add mainwindow.h mainwindow.cpp
git commit -m "feat(5.2-5.5): 三页界面切换、Model/View 与登录检测"

# 4) 患者对话框（对应步骤 5.7）
git add patientdialog.h patientdialog.cpp
git commit -m "feat(5.7): 患者新增/修改对话框与必填校验"

# 5) 文档
git add README.md docs/
git commit -m "docs: 实验报告、视频流程与操作说明"

# 6) 全部推送
git push -u origin main
```

**分次提交的好处**：`git log` 里能看到 `feat(5.1)`、`feat(5.2)`… 对应实验步骤，截图交作业更有说服力。

> 若已经一次性 commit 完想补救：可 `git reset --soft HEAD~1` 撤销提交（保留文件），再按上面分组重新 `git add` + `git commit`。**push 成功之后不要再改历史**，否则要 force push。

## 4. `.gitignore`（保证不上传垃圾文件）

项目根目录的 `.gitignore` 内容如下，上传前确认存在：

```gitignore
*.pro.user
*.pro.user.*
*.qmake.stash
.qmake.cache
build/
build-*/
debug/
release/
Makefile*
*.o
*.obj
*.exe
*.db
*.sqlite
.qtcreator/
```

`hospital.db` 被忽略是**故意的**：数据库由程序首次运行自动生成，不必上传二进制文件；报告里贴建表 SQL 即可。

## 5. 验证上传成功

1. 浏览器打开 `https://github.com/你的用户名/qt-hospital-qtsql`，能看到源码文件 + `docs/` + README。
2. 右上角显示 `Public`，旁边有 `N commits`。
3. 点 `N commits`，能看到按实验步骤分次的提交信息。

## 6. 常见报错速查

| 报错 | 原因 | 解决 |
|---|---|---|
| `Repository not found` | 网页仓库没建 / 名字写错 / 账号写错 | 先去网页建空仓库；核对 remote：`git remote -v`，错了用 `git remote set-url origin 正确地址` |
| `Authentication failed` | 用了登录密码 | 密码栏填 Personal Access Token |
| `403` | Token 没勾 `repo` | 重新生成 Token 勾 `repo` |
| `! [rejected] ... non-fast-forward` | 网页有本地没有的提交（建仓时勾了 README） | `git pull --rebase origin main` 后再 push；或重建**完全空**的仓库 |
| `fatal: not a git repository` | 没 `git init` 或 `cd` 错目录 | 先 `cd /d/QtProjects/HospitalDB` 再 `git init` |
| `Author identity unknown` | 没配用户名邮箱 | 按第 2 节配置全局 user.name / user.email |
| 中文文件名乱码 | Git 默认转义 | `git config --global core.quotepath false` |
| `LF will be replaced by CRLF` | 换行符提示，**不是报错** | 忽略即可 |

## 7. 截图取证（对应报告第六章「Github 日志」）

| 图 | 怎么截 | 保存名 |
|---|---|---|
| Git 日志 | `git log --oneline --graph`，终端拉高让全部提交可见，`Alt + PrintScreen` | `S15_git_log.png` |
| GitHub 提交历史 | 网页点 `N commits`，`F11` 全屏 + `Ctrl + 减号` 缩到 80%，`Win + Shift + S` 框选 | `S16_github_commits.png` |
| 仓库首页 | 文件列表 + README + `Public` 标识同框 | `S17_仓库首页.png` |

截图里**不要出现 Token、邮箱、真实隐私信息**。
