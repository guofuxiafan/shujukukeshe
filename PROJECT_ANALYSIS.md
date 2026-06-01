# 小组作业管理系统 (Groupwork Management) — 项目分析与 Bug 审查报告

> **生成日期**: 2026-06-01  
> **项目路径**: `D:\WHR\homework\2\ds\ks\groupwork_management`  
> **分析范围**: 全部源代码（34 个源文件）  
> **审查结论**: 发现 **10 个 Bug**，其中 **1 个严重 (Critical)**、**3 个高危 (High)**、**6 个中低危 (Medium/Low)**

---

## 一、项目概览

### 1.1 基本信息

| 属性 | 值 |
|------|-----|
| 项目名称 | `groupwork_management` |
| 版本 | 0.1 |
| 语言 | C++17 |
| 框架 | Qt 6.8.3（兼容 Qt5）|
| 构建系统 | CMake 3.16+ (Ninja) |
| 编译器 | MSVC 2022 (Visual Studio 2022 Community) |
| 数据库 | MySQL（通过 QMYSQL 驱动）|
| 平台 | Windows (Win32) |
| 版本控制 | Git |

### 1.2 项目功能

一个基于 Qt 的**小组作业管理桌面应用**，支持：

- **课程管理**：添加/删除/打开课程，按学期分组
- **项目与小组管理**：在课程下创建项目，每个项目下创建小组，小组内分配学生成员
- **学生名单管理**：批量添加/移除课程学生，按学号搜索，排序
- **数据可视化**：以树形结构展示"课程→项目→小组→成员"层级关系
- **未分组检测**：基于图遍历算法自动检测未加入任何小组的学生
- **AI 问答助手**：集成 OpenAI API（兼容接口），允许用自然语言查询数据库

---

## 二、项目架构

### 2.1 目录结构

```
groupwork_management/
├── main.cpp                    # 入口 — 全局样式表 + 翻译加载
├── mainwindow.h/.cpp/.ui       # 主窗口 — 课程列表 + 全局 AI 面板
├── CMakeLists.txt              # Qt6/5 构建配置 (Widgets+Sql+Network)
├── groupwork_management_zh_CN.ts  # 翻译文件（空）
│
├── model/                      # 数据模型层（纯结构体）
│   ├── course.h                #   课程 (id, name, semester, createdAt)
│   ├── student.h               #   学生 (id, studentId, name, className)
│   ├── project.h               #   项目 (id, courseId, name, description, createdAt)
│   ├── group.h                 #   小组 (id, projectId, name, topic)
│   └── groupmember.h           #   小组成员 (id, groupId, studentId, studentName, studentSid)
│
├── db/                         # 数据库连接层（单例）
│   ├── database.h              #   MySQL 连接管理 + 建表
│   └── database.cpp
│
├── dao/                        # 数据访问层（静态方法）
│   ├── coursedao.h/.cpp        #   课程 CRUD
│   ├── studentdao.h/.cpp       #   学生 CRUD + 多条件查询
│   ├── projectdao.h/.cpp       #   项目 CRUD
│   ├── groupdao.h/.cpp         #   小组 CRUD + 成员管理
│   └── coursestudentdao.h/.cpp #   课程-学生关联管理
│
├── algo/                       # 算法层
│   ├── graphtraversal.h/.cpp   #   图遍历：DFS / BFS / 联通分量 / 最短路 / 孤立点
│   ├── coursetree.h/.cpp       #   树遍历：前序 / 后序 / 层序 / 删除
│   └── queries.h/.cpp          #   查询算法：排序 / 二分搜索 / 未分组检测
│
├── llm/                        # AI 集成层
│   ├── llmprovider.h           #   抽象 LLM 接口
│   ├── openaiprovider.h/.cpp   #   OpenAI 兼容实现（同步阻塞请求）
│   └── llmconfigdialog.h/.cpp  #   API 配置对话框（QSettings 持久化）
│
└── ui/                         # UI 层
    ├── aichatwidget.h/.cpp     #   AI 聊天组件（可复用于全局和课程级）
    ├── projectwindow.h/.cpp    #   项目管理窗口（含3个Tab）
    ├── coursedialog.h/.cpp     #   课程编辑对话框
    ├── studentdialog.h/.cpp    #   学生管理对话框（双模式：管理/编辑）
    └── groupdialog.h/.cpp      #   小组编辑对话框（含成员管理）
```

### 2.2 数据库表结构 (MySQL)

```sql
courses (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    semester VARCHAR(20),
    created_at DATETIME DEFAULT NOW()
)

students (
    id INT AUTO_INCREMENT PRIMARY KEY,
    student_id VARCHAR(20) NOT NULL UNIQUE,  -- 学号
    name VARCHAR(50) NOT NULL,
    class_name VARCHAR(50)
)

course_students (
    id INT AUTO_INCREMENT PRIMARY KEY,
    course_id INT NOT NULL,
    student_id INT NOT NULL,
    UNIQUE (course_id, student_id),
    FOREIGN KEY (course_id) REFERENCES courses(id) ON DELETE CASCADE,
    FOREIGN KEY (student_id) REFERENCES students(id) ON DELETE CASCADE
)

projects (
    id INT AUTO_INCREMENT PRIMARY KEY,
    course_id INT NOT NULL,
    name VARCHAR(200) NOT NULL,
    description TEXT,
    created_at DATETIME DEFAULT NOW(),
    FOREIGN KEY (course_id) REFERENCES courses(id) ON DELETE CASCADE
)

`groups` (
    id INT AUTO_INCREMENT PRIMARY KEY,
    project_id INT NOT NULL,
    name VARCHAR(100) NOT NULL,
    topic VARCHAR(500),
    FOREIGN KEY (project_id) REFERENCES projects(id) ON DELETE CASCADE
)

group_members (
    id INT AUTO_INCREMENT PRIMARY KEY,
    group_id INT NOT NULL,
    student_id INT NOT NULL,
    UNIQUE (group_id, student_id),
    FOREIGN KEY (group_id) REFERENCES `groups`(id) ON DELETE CASCADE,
    FOREIGN KEY (student_id) REFERENCES students(id) ON DELETE CASCADE
)
```

### 2.3 数据流

```
用户操作 → UI 组件 → DAO 静态方法 → Database::instance().db() → MySQL
                              ↕
                         algo 层（排序/搜索/图遍历）
                              ↕
                     LLM Provider（自然语言→SQL→结果）
```

---

## 三、Bug 清单（共 10 个）

### 🔴 严重 (Critical) — 1 个

#### Bug 1: Use-After-Free — `onEditProject()` 中提前释放指针

**文件**: `ui/projectwindow.cpp`  
**位置**: 第 319–340 行  
**严重程度**: 🔴 Critical（可能导致程序崩溃）

```cpp
void ProjectWindow::onEditProject() {
    if (m_selectedProjectId < 0) return;
    auto *p = ProjectDAO::findById(m_selectedProjectId);  // ← 堆分配
    if (!p) return;

    QDialog dlg(this);
    // ... 设置 UI ...

    connect(btn, &QPushButton::clicked, [&]() {   // ← lambda 捕获 p (by ref)
        p->name = nameEdit->text().trimmed();      // ← 第 334 行
        p->description = descEdit->text().trimmed();// ← 第 335 行
        ProjectDAO::update(*p);                    // ← 第 336 行
        dlg.accept();
    });
    delete p;                                       // ← 第 339 行: p 被释放！
    if (dlg.exec() == QDialog::Accepted)            // ← 第 340 行: 模态阻塞
        refreshProjectTree();                       //     用户点击按钮 → 访问已释放的 p
}
```

**问题分析**:  
`dlg.exec()` 是模态调用，会阻塞直到用户关闭对话框。但 `delete p`（第 339 行）在 `dlg.exec()`（第 340 行）**之前**执行。用户点击"确定"按钮时，lambda 中的 `p->name` 等访问操作将操作已释放的内存，导致**未定义行为**（大概率崩溃或数据损坏）。

**对比参考 — `onEditGroup()` 中的正确写法**（第 369–383 行）:
```cpp
void ProjectWindow::onEditGroup() {
    auto *g = GroupDAO::findById(m_selectedGroupId);
    // ... 使用 g ...
    // ... dlg.exec() ...
    delete g;  // ← 在 exec() 之后释放，正确！
}
```

---

### 🟠 高危 (High) — 3 个

#### Bug 2: AI 聊天导致 UI 完全冻结

**文件**: `ui/aichatwidget.cpp`  
**位置**: 第 53–79 行 (`onSend()`) 及 `llm/openaiprovider.cpp` 第 35–40 行  
**严重程度**: 🟠 High

```cpp
// openaiprovider.cpp:35-40
QNetworkReply *reply = manager.post(request, QJsonDocument(body).toJson());
QEventLoop loop;
QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
QTimer::singleShot(30000, &loop, &QEventLoop::quit);
loop.exec();  // ← 同步阻塞主线程！
```

**问题分析**:  
`QEventLoop::exec()` 在 Qt 主线程中启动了一个**嵌套事件循环**。虽然它能处理网络事件，但会完全阻塞 UI 响应（窗口拖动、按钮点击、界面刷新等）。对于网络请求可能需要数秒甚至超时 30 秒的场景，用户体验极差。应改用异步方式（`QNetworkReply::finished` 信号）。

---

#### Bug 3: 数据库重连逻辑缺陷

**文件**: `db/database.cpp`  
**位置**: 第 17–35 行  
**严重程度**: 🟠 High

```cpp
bool Database::connect(const QString &host, int port,
                       const QString &dbName,
                       const QString &user, const QString &password) {
    if (m_db.isOpen()) return true;  // ← 如果已连接，直接返回，忽略新参数

    m_db = QSqlDatabase::addDatabase("QMYSQL", CONNECTION_NAME);
    // ... 设置连接参数 ...
}
```

**问题分析**:  
如果数据库已经连接（比如用 `localhost:3306`），用户想切换到另一个数据库（比如 `192.168.1.100:3307`），`connect()` 会检测到 `m_db.isOpen() == true` 并直接返回 `true`，**完全忽略新参数**。用户必须手动先调用 `close()` 才行。更严重的是，`close()` 中调用了 `QSqlDatabase::removeDatabase(CONNECTION_NAME)`，如果再次调用 `connect()`（再次 `addDatabase` 同名连接），可能导致 Qt 内部状态异常。

---

#### Bug 4: `StudentDAO::insert()` 静默吞掉重复键错误

**文件**: `dao/studentdao.cpp`  
**位置**: 第 74–81 行  
**严重程度**: 🟠 High

```cpp
bool StudentDAO::insert(const Student &s) {
    QSqlQuery q(Database::instance().db());
    q.prepare("INSERT INTO students (student_id, name, class_name) VALUES (?, ?, ?)");
    // ⚠️ 注意: 这里不是 INSERT IGNORE, 也没有 ON DUPLICATE KEY UPDATE
    q.addBindValue(s.studentId);
    q.addBindValue(s.name);
    q.addBindValue(s.className);
    return q.exec();  // ← 如果 student_id 重复，返回 false，但调用方不检查
}
```

**问题分析**:  
`students` 表的 `student_id` 列有 `UNIQUE` 约束。当插入重复学号时，MySQL 会报错 `Duplicate entry`，`q.exec()` 返回 `false`。但调用方（如 `groupdialog.cpp:192` 的 `onAddNewStudent()`）**没有检查返回值**，导致用户以为添加成功，实际上数据未入库。对比 `GroupDAO::addMember()`（第 89 行）使用了 `INSERT IGNORE`，正确处理了重复问题。

---

### 🟡 中危 (Medium) — 3 个

#### Bug 5: 所有 `findAll()` 方法未检查数据库连接状态

**文件**: `dao/coursedao.cpp`, `dao/studentdao.cpp`, `dao/projectdao.cpp`, `dao/groupdao.cpp`  
**严重程度**: 🟡 Medium

```cpp
std::vector<Course> CourseDAO::findAll() {
    std::vector<Course> result;
    QSqlQuery q(Database::instance().db());
    q.exec("SELECT ...");  // ← 如果数据库未连接，静默返回空结果
    while (q.next()) { ... }
    return result;
}
```

**问题分析**:  
当数据库未连接时，`q.exec()` 会失败，但返回值未被检查。调用方（如 `loadCourseList()`）会得到空列表，用户界面无任何错误提示，无法区分"无数据"和"数据库未连接"。应在方法开头添加连接状态检查或检查 `q.exec()` 返回值。

---

#### Bug 6: `refreshStudentTable()` 在断连状态下执行 N 次无效查询

**文件**: `ui/projectwindow.cpp`  
**位置**: 第 398–427 行  
**严重程度**: 🟡 Medium

```cpp
void ProjectWindow::refreshStudentTable() {
    auto students = StudentDAO::findByCourseId(m_course.id);  // 无连接检查
    // ...
    for (int i = 0; i < (int)students.size(); ++i) {
        // ...
        QSqlQuery q(Database::instance().db());
        q.prepare("SELECT g.name, g.topic FROM group_members gm ...");
        // ← 如果数据库未连接，查询失败但无处理
        // groupInfo 保持为空 → 所有学生显示"未分组"（误导）
    }
}
```

**问题分析**:  
当数据库断开后，`students` 列表可能为空，但如果有缓存数据，循环内的每条 SQL 都会失败。且 `q.exec()` 返回值未被检查，导致 `groupInfo` 始终为空，所有学生被错误地标记为"未分组"。

---

#### Bug 7: `onShowUngrouped()` 中 `findIsolated()` 性能问题

**文件**: `algo/graphtraversal.cpp`  
**位置**: 第 46–62 行  
**严重程度**: 🟡 Medium

```cpp
std::vector<int> GraphTraversal::findIsolated(const AdjList &graph) {
    for (int i = 0; i < (int)graph.size(); ++i) {
        bool hasEdge = !graph[i].empty();
        if (!hasEdge) {
            bool pointedTo = false;
            for (int j = 0; j < (int)graph.size() && !pointedTo; ++j) {  // O(V²)
                for (int neigh : graph[j]) {                               // O(E)
                    if (neigh == i) { pointedTo = true; break; }
                }
            }
            // ...
        }
    }
}
```

**问题分析**:  
对于一个有 V 个顶点、E 条边的图，最坏时间复杂度为 **O(V²·E)**。在当前场景下，每个小组的成员之间会建立全连接边（见 `projectwindow.cpp:491-496`），一个 N 人小组会产生 N(N-1) 条边。当班级人数很多时（如 200 人），性能下降明显。更高效的方法是在构建图时就维护每个顶点的入度数组，直接 O(1) 判断是否被指向。

---

### 🟢 低危 (Low) — 3 个

#### Bug 8: `onSearchStudent()` 未处理数据不一致的边界情况

**文件**: `ui/projectwindow.cpp`  
**位置**: 第 448–458 行  
**严重程度**: 🟢 Low

```cpp
if (found) {
    for (int row = 0; row < m_studentTable->rowCount(); ++row) {
        auto *item = m_studentTable->item(row, 0);
        if (item && item->text() == kw) {
            // ... 找到了，设置 label 并 return
        }
    }
    // ← 如果 for 循环结束仍未匹配（数据不一致），不会更新 label
    m_studentInfoLabel->setText(
        QString("找到学生 %1 %2，但不在当前课程中")
            .arg(found->studentId, found->name));
}
```

**问题分析**:  
如果二进制搜索在全局学生表中找到了学生，但该学生不在当前课程的学生列表中（正常情况），label 显示"但不在当前课程中"。但如果出现数据竞争或缓存不一致（学生确实在课程中但表格未正确渲染），程序也不会崩溃，只是 label 显示错误信息。影响极小。

---

#### Bug 9: `LLMProvider` 工厂方法硬编码

**文件**: `llm/openaiprovider.cpp`  
**位置**: 第 11–15 行  
**严重程度**: 🟢 Low

```cpp
LLMProvider* LLMProvider::create(const QString &apiKey,
                                  const QString &endpoint,
                                  const QString &model) {
    return new OpenAIProvider(apiKey, endpoint, model);
    // ← 永远返回 OpenAIProvider，工厂模式形同虚设
}
```

**问题分析**:  
虽然设计了 `LLMProvider` 抽象接口，但 `create()` 工厂方法硬编码返回 `OpenAIProvider`。若要接入其他 LLM 提供商（如 Anthropic、本地模型），必须修改源码。不过这更多是设计问题而非运行时 Bug。

---

#### Bug 10: 翻译文件为空，i18n 机制失效

**文件**: `groupwork_management_zh_CN.ts`, `main.cpp`  
**位置**: `main.cpp` 第 205–212 行  
**严重程度**: 🟢 Low

```cpp
const QString baseName = "groupwork_management_" + QLocale(locale).name();
if (translator.load(":/i18n/" + baseName)) {
    a.installTranslator(&translator);
    break;
}
```

**问题分析**:  
翻译文件 `groupwork_management_zh_CN.ts` 是空的（无任何 `<message>` 条目），且翻译资源路径 `:/i18n/` 需要 `.qm` 编译文件，但 CMakeLists.txt 中并未配置 `qt_add_translations` 或 `lrelease`。翻译加载静默失败，界面始终为硬编码中文。

---

## 四、代码质量观察（非 Bug）

### 4.1 可取之处

- **清晰的分层架构**：model → db → dao → algo → ui，职责分明
- **DAO 层使用预处理语句**：有效防止 SQL 注入
- **算法层独立封装**：图遍历、树遍历、排序搜索均解耦可复用
- **良好的 UI 交互**：模态对话框 + 确认提示，防止误操作
- **`INSERT IGNORE` 用于幂等操作**：`GroupDAO::addMember()` 和 `CourseStudentDAO::addStudentToCourse()` 正确处理了重复添加

### 4.2 可改进之处

| 类别 | 问题 | 建议 |
|------|------|------|
| 内存管理 | DAO `findById` 返回裸指针，调用方需手动 `delete` | 返回 `std::optional<Model>` 或 `std::unique_ptr` |
| 错误处理 | 大量 `q.exec()` 返回值未被检查 | 统一封装错误检查逻辑 |
| UI 响应 | 数据库操作在主线程同步执行 | 使用 `QThread` 或 `QtConcurrent` 异步查询 |
| 代码重复 | `mainwindow.cpp` 和 `projectwindow.cpp` 中的 `setDbSchema` 和 `setSqlExecutor` 逻辑几乎相同 | 提取为工厂函数 |
| 空方法 | `addProjectNode()` 和 `addGroupNode()` 是空实现 | 移除或完成实现 |
| 翻译支持 | i18n 机制未实际生效 | 配置 `lrelease` 并填充 `.ts` 文件 |
| 死代码 | `mainwindow.cpp` 中 `setupUI` 创建 `m_globalAI` 但设置了 `m_splitter` 分隔比例后从未在主面板直接使用 | 核实功能意图 |

---

## 五、总结

| 类型 | 数量 |
|------|------|
| 🔴 Critical (Use-After-Free) | 1 |
| 🟠 High (UI冻结 / 数据库逻辑 / 静默失败) | 3 |
| 🟡 Medium (异常处理 / 性能) | 3 |
| 🟢 Low (边界情况 / 设计) | 3 |
| **合计** | **10** |

**最紧急修复项**：Bug 1 (`onEditProject` use-after-free)，一行代码改顺序即可修复（将 `delete p;` 移到 `dlg.exec()` 之后）。

**次紧急修复项**：Bug 2 (AI 聊天 UI 冻结)、Bug 3 (数据库重连逻辑)、Bug 4 (学生插入静默失败)。

---

> *本报告由 Sisyphus 自动生成 — 仅审查 Bug，未修改任何源代码。*
