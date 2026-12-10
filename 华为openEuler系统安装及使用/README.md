# 实验六 · 在 VirtualBox 中安装和使用 openEuler

本实验在 Windows 11 64 位宿主机上，从 DVD 镜像安装 openEuler，最后拔掉虚拟光盘，从虚拟硬盘启动并完成文本文件操作。以下界面来自实际安装过程。安装启动菜单、安装摘要和镜像卷标均为 **openEuler 20.03 LTS x86_64**。

## 1. 在 Windows 上准备安装环境

准备两个文件：`VirtualBox-7.1.2-164945-Win.exe` 是 Windows 安装程序，`openEuler-20.03-LTS-x86_64-dvd.iso` 是稍后挂到虚拟机光驱的安装介质。课程包已提供两者。自行下载时选择 VirtualBox 的 Windows hosts 版本，以及 openEuler 的普通 DVD 镜像。镜像旁的同名 `.sha256sum` 文件给出校验值。[VirtualBox 下载](https://www.virtualbox.org/wiki/Downloads) · [openEuler 20.03 LTS 镜像与校验文件](https://repo.openeuler.org/openEuler-20.03-LTS/ISO/x86_64/)

在 ISO 所在目录打开 PowerShell，运行以下命令，将输出的 Hash 与官方校验文件逐位比对。

~~~powershell
Get-FileHash -Algorithm SHA256 .\openEuler-20.03-LTS-x86_64-dvd.iso
~~~

双击 VirtualBox 安装程序，按向导选择安装组件和安装位置。如果提示网络接口将短暂断开，先保存依赖网络的工作，再继续。允许安装驱动，点击“安装 → 完成”，打开 VirtualBox 管理器。可在“全局设定”中修改默认虚拟电脑位置，把虚拟硬盘放到空间充足的磁盘。软件安装目录和虚拟电脑目录可以分别设置。

## 2. 创建空虚拟机

1. 在管理器中点击“新建”。名称填 `OpenEuler`，类型选 Linux，子类型选 Other Linux，版本选 **Other Linux (64-bit)**。这里先留空 ISO，稍后手动挂载。
2. 内存填 **4096 MB**，处理器填 **1**，保持 EFI 未勾选。截图右侧的量程是宿主机可用资源，输入框里的数值才是分给虚拟机的资源。
3. 选择“现在创建虚拟硬盘”，采用 VDI，容量 **8 GB**，保留动态分配。确认摘要后点击“完成”。此时创建的是空机器，还没有操作系统。
4. 打开“设置 → 网络”，确认网卡 1 已启用、连接方式为 **NAT**。

![虚拟机硬件设置，4096 MB 内存与一个虚拟 CPU](images/hardware.png)

![虚拟硬盘设置，8 GB 动态分配](images/disk.png)

## 3. 挂载 DVD 并安装系统

在关机状态下打开“设置 → 存储”，选中控制器下的空光驱，点击右侧光盘图标，选择“选择虚拟盘文件”，打开准备好的 ISO。确认光驱旁显示镜像文件名，保留已连接的 VDI，点击“确定 → 启动”。

启动菜单出现后，选择 **Install openEuler 20.03-LTS** 并回车。想先检查介质时，可选 **Test this media & install**。进入语言选择页后，选“中文 → 简体中文（中国）”，点击“继续”。

![从 ISO 启动后的安装菜单](images/boot.png)

![安装程序版本与简体中文选择页](images/language.png)

在“安装信息摘要”中依次核对：

| 项目 | 本次选择及检查方法 |
| --- | --- |
| 安装位置 | 点击“安装位置”，选中新建的 **8 GiB ATA VBOX HARDDISK**，确认磁盘图标出现勾号，存储配置选“自动”，点击左上角“完成”。 |
| 安装源与软件选择 | 安装源显示“本地介质”，软件选择为“最小安装”。装好后进入命令行。 |
| 时间与键盘 | 时区选“亚洲/上海”，确认键盘布局适合输入登录密码。 |
| 网络和主机名 | 打开有线接口，返回摘要页确认“已连接”。可保留默认主机名。 |

![选择安装目标，仅选本次新建的虚拟硬盘](images/destination.png)

![开始安装前的完整摘要](images/summary.png)

确认目标盘无误后点击“开始安装”。在安装进度页打开“ROOT 密码”，设置并确认自己的密码；再打开“创建用户”，创建日常登录使用的普通用户，如需使用 sudo，可勾选授予管理员权限。保存后等待软件包安装和 initramfs 生成，直至出现安装完成提示。

## 4. 移除光盘，从硬盘登录

安装完成后退出安装器并正常关闭虚拟机。如果重启后又出现 Install 菜单，此时可以从该菜单关闭虚拟机。回到“设置 → 存储”，选中 **DVD 光驱**，点击光盘图标，选择“从虚拟驱动器中移除盘片”。保留 VDI 连接。再次启动，系统应从虚拟硬盘引导，进入 `login:` 提示符。

输入刚创建的用户名并回车，再输入密码并回车。密码输入过程中终端不回显字符。登录成功后逐条执行：

~~~bash
cat /etc/os-release
uname -m
whoami
df -h /
ip -br addr
~~~

用前两项核对发行版和 `x86_64` 架构；第三项核对当前用户；后两项查看根文件系统和网卡地址。**移除 ISO 后还能登录**，是判断安装到虚拟硬盘成功的关键。


<details>
<summary>实拍：从登录提示到进入命令行</summary>

**硬盘启动后等待登录**

![硬盘启动后等待登录](images/terminal/25.png)

**输入用户名后出现 Password 提示**

![输入用户名后出现 Password 提示](images/terminal/26.png)

**登录成功，进入命令行**

![登录成功，进入命令行](images/terminal/27.png)

</details>

## 5. 完成课程的目录和文本实验

课程要求在根目录下建立以学号和姓名全拼命名的目录，并在其中创建 `OpenEuler6.txt`。下面用虚构的 **student-demo** 演示。个人提交时在本地替换，公开截图继续使用示例值。

**创建目录。** 用拥有 sudo 权限的普通用户登录，执行以下命令。如果没有 sudo 权限，可由管理员创建目录并把所有者改为实际的普通用户名，然后回到普通用户继续。若同名实验目录已存在，请先检查内容，再决定是否复用。

~~~bash
sudo mkdir /student-demo
sudo chown "$(id -un):$(id -gn)" /student-demo
cd /student-demo
pwd
~~~


<details>
<summary>实拍：创建目录并打开实验文件</summary>

**mkdir 创建目录并用 ls 核对**

![mkdir 创建目录并用 ls 核对](images/terminal/28.png)

**cd 切换目录，用 vi 打开 OpenEuler6.txt**

![cd 切换目录，用 vi 打开 OpenEuler6.txt](images/terminal/29.png)

**vi 编辑文本**

![vi 编辑文本](images/terminal/30.png)

</details>

**练习五种文本写入方式。** 先用 `vi OpenEuler6.txt` 打开文件，按 `i` 输入 `student-demo`，按 Esc，输入 `:wq` 回车。执行 `cat OpenEuler6.txt` 应看到同一行。再用不同文件练习余下四种方式。首次运行时 `>` 创建或覆盖文件，`>>` 向末尾追加。

~~~bash
echo 'line one' > notes.txt
printf '%s\n' 'line two' >> notes.txt
cat -n notes.txt

cat > multi.txt <<'END'
first line
second line
END
cat multi.txt

printf '%s\n' 'screen and file' | tee tee.txt
cat tee.txt
~~~


<details>
<summary>实拍：写入文本并读回核对</summary>

**echo 写入一行**

![echo 写入一行](images/terminal/31.png)

**cat 核对首次写入**

![cat 核对首次写入](images/terminal/32.png)

**printf 追加两行**

![printf 追加两行](images/terminal/33.png)

**cat -n 核对行号**

![cat -n 核对行号](images/terminal/34.png)

**cat 多行输入**

![cat 多行输入](images/terminal/35.png)

**cat 核对多行文件**

![cat 核对多行文件](images/terminal/36.png)

**tee 同时写入文件并输出**

![tee 同时写入文件并输出](images/terminal/37.png)

</details>

**查看、复制并核对。** 第一条命令应打印文件前两行，第二条只打印最后一行。`stat` 显示大小、权限和修改时间。`cmp` 比较副本内容，两个文件相同时执行后面的提示。

~~~bash
head -n 2 notes.txt
tail -n 1 notes.txt
ls *.txt
ls -l notes.txt
stat notes.txt
cp notes.txt notes-copy.txt
cmp notes.txt notes-copy.txt && echo '副本一致'
rm -i notes-copy.txt
ls *.txt
~~~

在删除提示处核对文件名后输入 `y`。这时列表里应保留 `notes.txt`，副本已消失。


<details>
<summary>实拍：截取文本、查看文件属性、复制和删除</summary>

**head 查看开头**

![head 查看开头](images/terminal/38.png)

**tail 查看末行**

![tail 查看末行](images/terminal/39.png)

**ls 列出文本文件**

![ls 列出文本文件](images/terminal/40.png)

**ls -lh 查看文件属性**

![ls -lh 查看文件属性](images/terminal/41.png)

**stat 查看详细属性**

![stat 查看详细属性](images/terminal/42.png)

**cp 复制文件**

![cp 复制文件](images/terminal/43.png)

**rm -i 确认删除副本**

![rm -i 确认删除副本](images/terminal/44.png)

</details>

**练习目录操作。** 下面仅清理本例新建的练习子目录。若 `mkdir practice` 提示目录已存在，先停止，另选空目录练习。

~~~bash
mkdir practice
cd practice
touch empty.txt
mkdir -p level1/level2
ls -la
pwd
cd ..
pwd
rm -ri practice
cd ~
pwd
~~~


<details>
<summary>实拍：隐藏文件、切换目录及多层目录操作</summary>

**ls -a 查看隐藏文件**

![ls -a 查看隐藏文件](images/terminal/45.png)

**cd .. 返回上级目录**

![cd .. 返回上级目录](images/terminal/46.png)

**touch 创建文件并核对**

![touch 创建文件并核对](images/terminal/47.png)

**递归列出并清理练习子目录**

![递归列出并清理练习子目录](images/terminal/48.png)

**mkdir -p 创建多层目录**

![mkdir -p 创建多层目录](images/terminal/49.png)

</details>

最后可回到 `/student-demo`，重新查看 `OpenEuler6.txt`。能在重启后读回文件，就完成了从安装、启动到数据持久化的验证。实验取证可依次记录安装摘要、移除 ISO 后的系统版本、文件内容与属性，以及副本核对和删除结果。

## 常见问题

| 现象 | 处理方法 |
| --- | --- |
| 安装 VirtualBox 到自选目录时失败 | 本次实验曾遇到目录权限问题。先使用安装程序默认位置和管理员授权重试；较大的 VDI 可单独放到另一块盘。 |
| 第一次启动提示没有可启动介质 | 关机，在“存储”中检查 ISO 是否挂在光驱上，再启动。 |
| 安装位置仍有警告，“开始安装”不可用 | 再次进入“安装位置”，确认虚拟盘有勾号，再点击“完成”返回摘要。 |
| 重启又回到安装向导 | 退出并移除光驱中的 ISO，确认虚拟硬盘已连接，再从硬盘启动。 |
| 最小安装后出现黑底登录界面 | 这是本次实验的正常界面。看到 `login:` 后输入用户名；若等候超时又回到该提示，从用户名重新输入。 |
| vi 报 E325，提示交换文件已存在 | 先确认是否还有其他编辑会话。若上次异常退出，可在文件所在目录用 `vi -r OpenEuler6.txt` 恢复，将结果另存并核对。确认恢复完成且没有其他会话后，再处理遗留的交换文件。 |

<details>
<summary>实拍：上次编辑异常退出后的 E325 提示</summary>

**vi 的 E325 交换文件恢复提示**

![vi 的 E325 交换文件恢复提示](images/terminal/50.png)

</details>
