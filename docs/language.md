# 语言与兼容性清单

目标为 COMSOL 6.4。P1 只确认下列结构能生成语法树和位置诊断。没有实机对照的细节为暂定规则。每项后续须分别记录解析、独立求值、宿主求值和实机验证状态。

## P1 可执行语法

|入口或结构|示例|约束|
|---|---|---|
|默认 Expression|1/2[m]|恰好一个表达式，读到输入末尾|
|Input::List|range(0,.2,1) 2, 3|空格或逗号分隔，可混合区间和单值|
|数字|123、.25、1.、1e+6、2.5E-3|符号单独解析，指数必须有数字|
|名称|comp1.ht.rho、k_B_const、pi、i、j、Inf、NaN|ASCII 字母或下划线起始，后续允许数字。常量和变量在语义阶段区分|
|标签|withsol('sol1',T)、identity("3x5")|单双引号均可，同类引号重复表示转义，保留原文|
|函数|f()、if(x>0,log(x),0)|调用的第一个子节点是被调用名称，其余是逗号分隔的实参|
|列表和嵌套数组|cos({0 pi/4 pi/2})、{{1,2},{3,4}}|非空，逗号或空白分隔，形状留待 P6 检查|
|单位后缀|L[1/s]、3.6[N][m]、{1,2}[µm]|作为整体保存，拒绝空、嵌套或未闭合方括号|
|张量|Aᵀ、A:B、a × b、A · b、∇T、∇ · q、∇ × v|识别 UTF-8 运算符，保留操作符区间|
|成员与展开|r.1、f(r.1..n)、g(r.1..2)|区分小数点、限定名、分量和展开|

节点 span 覆盖完整表达式，token 覆盖操作符、叶子或开括号，顶层 List 用零宽锚点。源码区间均为零起点半开字节区间。返回首个错误，递归深度超过 128 时停止。P1 暂按一个超集识别各上下文，后续按输入场景约束可用运算。

从强到弱的结合次序依据[运算符表](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/comsol_ref_definitions.21.035.html)。

1. 分组、数组、限定名、调用、分量、张量转置和梯度。
2. 幂 ^。
3. 一元 !、-、+。
4. 方括号单位。
5. *、/、·、×、:。
6. 加减。
7. <、<=、>、>=。
8. ==、!=。
9. &&。
10. ||。
11. 列表分隔，由所在入口处理。

0<x<1 按 (0<x)<1 解析。幂暂定右结合，其余二元左结合。空白遇到二元加减时优先组成运算，负元素建议显式逗号分隔。连续幂、负指数与单位、空白符歧义、字符串转义及 Unicode 标识符范围待实机验证。前置 [mm] 3、@ 和隐式乘法不在 P1 默认语法内。

## P2–P5 单位和数值

按[标准单位语法](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/comsol_ref_modeling.19.093.html)解析乘、除、幂、括号、1 和单位名。静态表区分符号、完整名称、别名、可用前缀和单位系统。完整名称优先，再试最长合法前缀。覆盖 SI、CGS、英制及工程单位，区分 mW 和 MW、min 和前缀，接受 milliampere 和 mA，拒绝 mampere 和 milliA。单位符号与变量符号分开查找。

量纲向量依次为质量、长度、时间、电流、温度、物质的量、发光强度。指数用约分后的有理数，检查溢出。单位含量纲、比例和偏移。内部默认 SI，保留模型基础单位系统的输入输出语义。后缀是乘法。L=2[m] 时 L[1/s] 得 2[m/s]，L[mm] 得面积。1/2[m] 得 0.5[1/m]，(1/2)[m] 得 0.5[m]。

[温度](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/comsol_ref_modeling.19.104.html)按完整单位判断偏移。覆盖 °C、degC、°F、degF、K、R、Ra。100[degC] 得 373.15[K]，373.15[1/degC] 得 100[1/K]，100[degC/K] 得 100。不能逐个符号直接应用偏移。

默认 Strict 要求加减、比较和分支兼容量纲，拒绝长度加时间及 sin(3[kg])。Comsol 策略区分未知、不一致、与输入期望不符三种诊断，区分警告与错误。SI 下 0.5+33[mm] 得 0.533[m]。未验证的冲突禁止静默丢单位。参考[错误处理](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/comsol_ref_modeling.19.060.html)。

支持 double 与 complex<double>，内建数学及物理常量、三角、指数、对数、根式、复数和特殊函数逐项建表。比较结果为 0 或 1。if 每个采样点仅执行选中分支。范围支持 range(start,end) 和 range(start,step,end)，负步长、方向不匹配、零步长、舍入端点及超大长度分别测试。参考[范围与向量](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/comsol_ref_definitions.21.049.html)。

## P6–P9 张量及宿主

标量形状为空，向量、矩阵及任意阶张量按轴记录长度。每个物理张量共享量纲。{1[mm],2[cm],3[m]} 归一为 {0.001,0.02,3}[m]。加减要求形状和量纲兼容。乘除支持标量扩展与逐元素计算，量纲指数相加减。幂乘指数。缩并相加量纲，dot 缩并一轴，冒号按 Frobenius 约定缩并两轴。转置和 norm 保持量纲，逆矩阵取反，n 阶行列式乘 n。一般广播须逐项验证。

[Physics Builder 张量表](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/physics_builder_manual_design.42.15.html)还需覆盖 cross、gradient、gradientT、divergence、curl、curlT、identity、inverse、determinant、transpose、normalize、sum、deviatoric、maxElem、minElem、array、对称化、分量展开及坐标系操作。按[内建运算符](https://doc.comsol.com/6.4/doc/com.comsol.help.comsol/comsol_ref_definitions.21.039.html)逐项登记可用上下文、参数求值时机、量纲、形状及导数规则。需要场或历史解的操作见[宿主契约](plan.md)。
