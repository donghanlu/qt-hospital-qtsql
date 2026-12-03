# 实验三：医院诊疗系统（QtSQL + Model/View）

Qt / C++ 实现的简单医院诊疗系统用户信息管理应用。SQLite 数据库，Model/View 结构，界面三页切换，支持登录检测与患者信息的增删改查。代码简洁基础，界面只有文字与颜色、无图标，底部固定显示开发者姓名学号。选做内容（医生管理、科室管理、操作记录）未实现。

## 功能

- 登录检测：默认账号 `admin` / `123456`，区分空输入、错密码、正确登录
- 三页界面：`QStackedWidget` 管理 登录页 → 欢迎页 → 患者管理页
- 患者管理：列表显示、按姓名模糊查询、新增、修改、删除（带确认）
- Model/View：`QSqlTableModel` + `QTableView`，性别列用自定义代理
- 数据一致性：每次写库后 `select()` 刷新，失败弹明确错误
- 底部小字：`开发者：董寒璐    学号：2024414290108`

## 运行环境

- Qt 6.7.3 / 6.11.2 均可（本工程用 6.11.2 MinGW 实测编译通过），需要 `sql` 模块与 QSQLITE 驱动（Qt 默认自带）
- Git（上传用）

## 编译运行

### 方式 A：Qt Creator（推荐）

1. 打开 Qt Creator → `文件` → `打开文件或项目...` → 选 `HospitalDB.pro`
2. Configure Project 勾选 `Desktop Qt 6.11.2 MinGW 64-bit`（实验环境 6.7.3 同理）
3. `Ctrl + R` 运行

> 若项目路径含中文，Qt 5/部分 Qt 6 环境会因 `-I` 路径乱码报 `codeeditor.h: No such file or directory` 之类的错。请把工程放到**纯英文路径**（如 `D:\QtProjects\HospitalDB`）再打开。

### 方式 B：命令行

```bash
cd /d D:\QtProjects\HospitalDB
set PATH=D:\Qt\6.11.2\mingw_64\bin;D:\Qt\Tools\mingw1310_64\bin;%PATH%
qmake HospitalDB.pro
mingw32-make
release\HospitalDB.exe
```

Qt 6.7.3 把上面两个路径换成对应版本即可，源码无需改动。

## 目录结构

```
HospitalDB/
├── HospitalDB.pro          工程文件
├── main.cpp                程序入口
├── database.h / .cpp       数据库单例：连接、建表、登录校验
├── mainwindow.h / .cpp     主窗口：三页 UI、Model/View、增删改查
├── patientdialog.h / .cpp  新增/修改患者对话框
├── README.md               本文件
├── .gitignore              忽略编译产物与数据库文件
└── docs/
    ├── 实验报告参考.md       按模板逐条对应的实验报告（含代码与截图位）
    ├── 视频展示流程.md       录屏分镜脚本（9 幕）
    ├── GitHub上传流程.md     从建仓到 push 的完整步骤
    ├── 数据库操作流程.md     代码与数据库数据流说明
    └── screenshots/         运行截图（S01 登录页、S02 欢迎页、S03 患者管理页）
```

## 数据库说明

- 类型：SQLite，文件 `hospital.db` 由程序首次运行自动创建在 exe 所在目录
- 表：`Patient`（患者信息，ID 为主键）、`User`（登录账号，默认 admin/123456）
- 医生表、科室表、操作记录表为选做，未建
- 查看方式：Navicat / DB Browser for SQLite 打开 `.db` 文件；或用 Python `sqlite3`

## 演示数据

程序启动后 `Patient` 表为空，可自行添加；测试时建议先加 3 条：

| ID | 姓名 | 性别 | 身高 |
|---|---|---|---|
| P001 | 张三 | 男(0) | 170 |
| P002 | 李四 | 女(1) | 160 |
| P003 | 王五 | 男(0) | 175 |

## 文档

- 实验报告 → `docs/实验报告参考.md`
- 录屏怎么做 → `docs/视频展示流程.md`
- 上传 GitHub → `docs/GitHub上传流程.md`
- 代码与数据库流程 → `docs/数据库操作流程.md`
