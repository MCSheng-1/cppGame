# MCS_cppGame

<p align="center">
  <img src="assets/icon.png" width="128" alt="MCS_cppGame">
</p>

> OIer 自制 C++ 小游戏集 · 纯 C++ 实现 · 单文件 Game.cpp

<p>
  <img src="https://img.shields.io/badge/language-C%2B%2B-blue" alt="language">
  <img src="https://img.shields.io/badge/platform-Windows-lightgrey" alt="platform">
  <img src="https://img.shields.io/badge/license-MIT-green" alt="license">
  <img src="https://img.shields.io/badge/version-1.4-orange" alt="version">
</p>

<p align="center">
  🌐 <a href="https://mcsheng-1.github.io/cppGame/"><strong>官网 · 项目主页</strong></a>
</p>

OIer 自制的 C++ 小游戏合集，纯 C++ 实现，无第三方依赖。目前包含三款经典游戏：

| 游戏 | 类型 | 对战模式 | 亮点 |
| :---: | :---: | :---: | :---: |
| 🃏 **斗地主** | 扑克 | 人机（简单 AI） | 单张/对子/三带/炸弹/王炸/顺子/连对/飞机 |
| ♟️ **中国象棋** | 棋类 | 双人本地 | 存档、悔棋、将军提示、王不见王 |
| 💣 **扫雷** | 益智 | 单人 | BFS 自动展开、插旗、问号、自定义难度、作弊模式 |

---

## 目录

- [下载与运行](#下载与运行)
- [使用说明](#使用说明)
- [从源码编译](#从源码编译)
- [反馈与贡献](#反馈与贡献)
- [许可证](#许可证)

---

## 下载与运行

前往 **[Releases 页面](https://github.com/MCSheng-1/cppGame/releases)** 下载最新版本的 Game.exe，双击即可运行，**无需安装、无需依赖**。

首次运行可能被 Windows Defender SmartScreen 拦截（因为程序未做代码签名）：

1. 在拦截弹窗点击 **「更多信息」**

![输入图片说明](images/Windows%20%E5%B7%B2%E4%BF%9D%E6%8A%A4%E4%BD%A0%E7%9A%84%E7%94%B5%E8%84%91/%E7%AC%AC%E4%B8%80%E6%AD%A5.png)

2. 再点击 **「仍要运行」**

![输入图片说明](images/Windows%20%E5%B7%B2%E4%BF%9D%E6%8A%A4%E4%BD%A0%E7%9A%84%E7%94%B5%E8%84%91/%E7%AC%AC%E4%BA%8C%E6%AD%A5.png)

> 🔒 **安全性说明**：程序完全安全，"仍要运行"没有风险。如不放心可审计全部源码（在本仓库的 [Game.cpp](src/Game.cpp)），代码量不大。

---

## 使用说明

程序启动后进入主菜单，**输入对应数字**选择游戏，进入游戏后按界面提示操作。当前为控制台交互。

### 🃏 斗地主
- 人机对战，跟随提示输入要出的牌。
- 支持牌型：单张、对子、三带一、三带二、顺子、连对、飞机、炸弹、王炸。

### ♟️ 中国象棋
- 双人对战，按「起始位置 -> 目标位置」的坐标格式走子。
- 支持：存档、读档、悔棋、将军提示、王不见王判定。

### 💣 扫雷
- 选择难度后开始，按提示输入坐标进行翻开 / 插旗 / 标问号。
- 空白区域通过 BFS 自动展开；可选作弊模式查看地雷布局。

> 具体输入格式以游戏内实时提示为准。

---

## 从源码编译

项目为单文件实现，不依赖任何第三方库。需要支持 **C++17** 的 MinGW（GCC 8 以上）。

1. clone 或下载仓库的 zip

2. 找到 [Game.cpp](src/Game.cpp)

3. 用 MinGW 编译（图标与版本信息由 [app.rc](src/app.rc) 提供）

```bat
cd src
windres app.rc -O coff -o app.res
g++ -Os -s -std=c++17 Game.cpp app.res -o Game.exe -static
```

> MinGW 可以从 [MSYS2](https://www.msys2.org/) 获取，装好后在 **MSYS2 UCRT64** 终端（或把 `C:\msys64\ucrt64\bin` 加入 PATH）中编译。
>
> 不需要图标时可跳过 `windres` 与 `app.res`，直接 `g++ -Os -s -std=c++17 Game.cpp -o Game.exe`。
>
> 更换图标后建议先跑 `python assets/check_icon.py` 自检（尺寸、引用路径、是否需要重编，需要 Pillow）。

---

## 反馈与贡献

非常欢迎指出不足、提出建议！

- 🐛 **提 Issue**：[新建 Issue](https://github.com/MCSheng-1/cppGame/issues/new)
- 📧 **邮箱**：mcsgameconnect@163.com

---

## 许可证

本项目基于 [MIT License](LICENSE) 开源。