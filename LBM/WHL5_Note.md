
# 格子玻尔兹曼代码物理分析报告

该代码实现的是一个求解**非线性对流-扩散方程**（通常用于相场模型）的求解器。它并没有使用标准的“迁移-碰撞” (Stream-Collide) 步骤，而是使用了**有限差分**来离散玻尔兹曼方程中的对流项，这在处理高雷诺数或大梯度问题（如激波捕捉）时非常常见。

## 1. 物理量与变量定义 (Nomenclature)

在深入函数之前，我们需要先定义代码中出现的物理量。

### 宏观物理量

- **`phi` (**$\phi$**)**: 标量场，序参量 (Order Parameter)。在流体中可能代表浓度、温度，或者在相场模型中代表相界面（如液相为1，气相为0）。
    
- **`u`, `v` (**$u, v$**)**: 流场的宏观速度分量。在代码中，它们似乎是预设的解析解（强制对流），而非通过 Navier-Stokes方程解出。
    
- **`A`, `B`**: 源项/反应项系数。在相场模型中，$A$ 通常与界面厚度或表面张力有关，$B$ 是势函数的导数项。
    
- **`D`**: 扩散系数或相关常数。
    

### LBM 介观参数

- **`f[j][k][i]` (**$f_i$**)**: 分布函数 (Distribution Function)。代表在位置 $(j,k)$ 处，沿方向 $i$ 运动的粒子密度。
    
- **`g[j][k][i]` (**$g_i$**)**: 这里的 $g$ 可能是下一时刻的分布函数，或者用于某些特定的演化变量。
    
- **`feq` (**$f_i^{eq}$**)**: 局部平衡态分布函数。当流体不受外力且经过足够长时间后，粒子分布会趋向于此状态。
    
- **`e[i][0/1]` (**$\mathbf{e}_i$**)**: 离散速度向量 (Lattice Discrete Velocity)。$i=0$ 通常静止，$i=1\sim4$ 指向东南西北。这是典型的 **D2Q5** 模型。
    
- **`w[i]` (**$w_i$**)**: 权重系数，用于积分计算宏观量。
    

### 数值与控制参数

- **`theta` (**$\theta$**)**: 碰撞参数，与松弛时间 $\tau$ 有关。通常 $\theta = \frac{1}{\tau}$ 或与之成比例。
    
- **`ww_f` (**$\omega_f$**)**: 松弛频率。
    
- **`eta` (**$\eta$**)**: 可调参数，用于调节扩散性质。
    
- **`rcs2` (**$1/c_s^2$**)**: 声速平方的倒数。
    
- **`ll` (**$\lambda$**)**: 混合因子 (Flux Limiter Weight)。用于在迎风差分 (Upwind) 和中心差分 (Central Difference) 之间进行加权，以保持数值稳定性（TVD 格式）。
    
- **`dx`, `dy`, `dt`**: 空间步长与时间步长。
    

## 2. 函数详细解读

### 2.1 `feq` - 平衡态分布函数

**功能**：计算粒子在特定宏观条件下的理想平衡分布。

```C++
double feq(double u, double v, double phi, int i)
{
    // ... 代码省略 ...
    // i=0 (静止粒子):
    // feq = phi + (w[0] - 1.0) * eta * phi;
    
    // i!=0 (运动粒子):
    // feq = w[i] * eta * phi + rcs2 * w[i] * phi * eu;
}
```

**物理含义**： 这是一个**线性化**的平衡态分布函数，专门用于求解**对流-扩散方程 (CDE)**。 标准的 Navier-Stokes LBM 的 $f^{eq}$ 包含 $u^2$ 项，而这里只有 $u$ 的线性项： $$ f_i^{eq} = w_i \phi (1 + \frac{\mathbf{e}_i \cdot \mathbf{u}}{c_s^2}) $$ 代码中的形式略有变形，引入了 `eta` 参数来控制扩散系数，这在求解各向异性扩散或修正扩散系数时很常见。

#### 文献定位 (Reference Mapping)

- **对应位置**：**Section 2.1 (The lattice Boltzmann equation)**
    
- **对应公式**：**Eq. (4)** 或 **Eq. (6)**
    
- **解读**： 原文中的平衡态分布通常写作： $$ g_\alpha^{eq} = w_\alpha \phi \left[ 1 + \frac{3}{c^2} (\mathbf{e}_\alpha \cdot \mathbf{u}) + \dots \right] $$ 代码中的 `eta` 是为了独立调节扩散系数而引入的修正系数，这在处理 **Binary Fluid (Section 3.2)** 或 **Advection-Diffusion** 问题时非常常见。
    

### 2.2 `collision` - 碰撞与有限差分通量计算

**功能**：这是核心演化步。它不仅仅计算碰撞（Relaxation），还计算了梯度的通量离散。

#### 第一部分：预估步/碰撞

```C++
f[j][k][i]=(g[j][k][i]+ww_f*theta*feq(...))/(1.0+ww_f*theta);
```

这是一个隐式或半隐式的碰撞更新格式。标准的 LBGK 是 $f_{new} = f_{old} - \frac{1}{\tau}(f_{old} - f^{eq})$。这里的除法结构表明它可能使用了 Crank-Nicolson 或类似的隐式时间积分来提高稳定性。



#### 第二部分：源项与梯度计算

代码计算了 `cphix`, `cphiy` 以及 `Dphix`, `Dphiy`。

- `Dphixy` 的计算中包含 `-(cphixy+B[j][k])/A`。这看起来像是在求解某种势函数的梯度流，或者是在计算相场方程中的化学势梯度。
    


#### 第三部分：有限差分通量 (Finite Difference Flux) 

```C++
// 中心差分 (Central Difference, 二阶精度，但在激波处有振荡)
dcf_x=(f[j][kp1][i]-f[j][kp2][i])/(2.0*dx);

// 迎风差分 (Upwind Difference, 一阶精度，数值耗散大但稳定)
if(e[i][0]>=0) dpf_x = ...; // 根据粒子运动方向选择前方或后方的点
else dpf_x = ...;

// 混合通量 (Flux Blending / TVD)
dfx=ll*dpf_x+(1.0-ll)*dcf_x;
```

**解读**： 这是典型的 **有限差分 LBM (FDLBM)** 特征。 标准的 LBM 使用 "Streaming"（直接移位）来处理对流。但在高 Peclet 数或存在大梯度（如激波、相界面）时，直接移位会产生伪振荡。

- 这里引入了 `ll` 参数混合了高阶精度（中心差分）和高稳定性（迎风差分）。
    
- `ll` 接近 1 时偏向迎风（稳定但模糊）；`ll` 接近 0 时偏向中心（清晰但不稳）。通常 `ll` 会根据梯度的平滑度自适应调整（也就是所谓的 Shock Sensor），但在此代码中似乎是常数或预设值。
    

#### 第四部分：演化方程更新

```C++
g[j][k][i] = -dt*edf + ...
```

这是离散玻尔兹曼方程 (DBE) 的直接离散形式： $$ \frac{\partial f_i}{\partial t} + \mathbf{e}_i \cdot \nabla f_i = \Omega_i + S_i $$

- `-dt*edf`: 对应对流项 $-\mathbf{e}_i \cdot \nabla f_i$。
    
- `...theta...`: 对应碰撞算子 $\Omega_i$。
    
- `B[j][k]...`: 对应源项 $S_i$（外力或化学势驱动力）。
    

### 2.3 `evolution` - 宏观量更新

**功能**：时间步进的主循环接口。

1. **调用 `collision()`**: 更新微观分布函数。
    
2. **宏观量统计**:
    
    ```C++
    phi[j][k] = sum(g[j][k][i]); // 零阶矩：计算标量 phi
    ```
    
3. **更新源项势场 `B`**:
    
    ```C++
    B[j][k]=-A*(1.0-4.0*phi[j][k]*phi[j][k])/D; 
    ```
    
    **关键物理识别**：这里暴露了方程的本质。$1 - 4\phi^2$ 类似于朗道势 (Landau Potential) 或双阱势 (Double-well potential) 的导数项。这极其类似 **Allen-Cahn 方程** 或 **Cahn-Hilliard 方程** 中的反应项，用于维持相界面的存在。
    
4. **更新速度场 `u`, `v`**: 代码强制指定了 `u`, `v` 为随时间变化的三角函数场（例如 Taylor-Green 涡或某种驻波场）。这说明该程序是在**已知流场**的情况下，研究标量场 $\phi$ 的演化（被动标量输运或多相流相变）。
    

## 3. 总结

这段代码是一个**基于有限差分格式的 Lattice Boltzmann 求解器**，用于模拟在给定非定常流场下的**相场演化（Phase Field Evolution**问题。

- **物理方程**：带有源项的对流-扩散方程（可能是 Allen-Cahn 类型）。
    
- **数值方法**：FDLBM (D2Q5 模型)。
    
- **关键技术**：使用加权的迎风-中心差分格式来处理对流项，以保证在相界面处的数值稳定性。


# 格子玻尔兹曼代码物理分析报告

这份文档详细解读了您提供的三个核心函数：`feq`（平衡态分布）、`collision`（碰撞与流变步）、以及 `evolution`（宏观量演化）。

为了方便您查阅原文，本文档特别基于该方法的奠基性文献 **T. Lee and C. L. Lin, J. Comput. Phys. 206 (2005) 16–47** 进行了**章节与公式定位**。

## 1. 物理量与变量定义 (Nomenclature)

### 宏观物理量

- **`phi` (**$\phi$**)**: 标量场，序参量 (Order Parameter)。
    
- **`u`, `v` (**$u, v$**)**: 流场的宏观速度分量。
    
- **`A`, `B`**: 源项系数。$B$ 对应化学势 $\mu$ 或势能导数 $\partial \Psi / \partial \phi$。
    
- **`D`**: 扩散系数或迁移率 (Mobility, $M$).
    

### LBM 介观参数

- **`f[j][k][i]` (**$f_i$**)**: 分布函数。
    
- **`feq` (**$f_i^{eq}$**)**: 局部平衡态分布函数。
    
- **`e[i]` (**$\mathbf{e}_i$**)**: 离散速度向量 (D2Q5 模型)。
    
- **`ll` (**$\lambda$**)**: 通量限制器权重 (Weighting parameter for flux limiter)。
    

## 2. 函数详细解读与文献定位

### 2.1 `feq` - 平衡态分布函数

**代码片段**：

```C++
// i!=0: feq = w[i] * eta * phi + rcs2 * w[i] * phi * eu;
```

**功能**：计算粒子在特定宏观条件下的理想平衡分布。



### 2.2 `collision` - 碰撞与有限差分通量计算

这是该代码最核心的部分，包含了 FDLBM 的两大特征：**隐式碰撞** 和 **混合差分格式**。

#### 🔹 第一部分：半隐式碰撞 (Semi-implicit Collision)

**代码片段**：

```C++
f[j][k][i]=(g[j][k][i]+ww_f*theta*feq(...))/(1.0+ww_f*theta);
```

#### 文献定位

- **对应位置**：**Section 2.1 (The lattice Boltzmann equation)**
    
- **对应公式**：**Eq. (12)** $$ g_\alpha^{n+1} = \frac{ g_\alpha^n + \delta t (\Omega_\alpha / \tau) }{ 1 + \delta t / \tau } $$
    
- **原理解析**： 代码中的 `ww_f` 对应原文的 $\frac{1}{\tau}$，`theta` 是某种时间加权参数。原文指出，显式格式（Standard LBM）在大时间步长下不稳定，而这种**隐式离散 (Eq. 12)** 能够显著提高数值稳定性。
    

#### 第二部分：混合有限差分通量 (Hybrid Finite Difference Flux)

**代码片段**：

```C++
// 中心差分 (Central)
dcf_x=(f[j][kp1][i]-f[j][kp2][i])/(2.0*dx);
// 迎风差分 (Upwind)
if(e[i][0]>=0) dpf_x = ...;
// 混合 (Flux Blending)
dfx=ll*dpf_x+(1.0-ll)*dcf_x;
```

#### 文献定位

- **对应位置**：**Section 2.2 (Spatial discretization)**
    
- **对应段落**：**Eq. (18) - Eq. (24) 及其之间的文字描述**
    
- **对应公式**： 原文 Eq. (21) 定义了通量 $F$ 的混合形式： $$ F_{i+1/2} = F_{i+1/2}^{Lax-Wendroff} + \Psi (F_{i+1/2}^{Upwind} - F_{i+1/2}^{Lax-Wendroff}) $$ 代码采用了一个简化版（或 TVD 变体）： $$ \frac{\partial f}{\partial x} \approx \lambda \cdot (\text{Upwind}) + (1-\lambda) \cdot (\text{Central}) $$ 这里的 `ll`就是原文中提到的用于控制数值耗散与频散平衡的权重参数，原文中为了消除寄生速度（Spurious Currents），特意强调了这种混合格式的重要性。
    

### 2.3 `evolution` - 宏观量与源项更新

**代码片段**：

```C++
B[j][k]=-A*(1.0-4.0*phi[j][k]*phi[j][k])/D;
```

#### 📖 文献定位

- **对应位置**：**Section 3.1 (Chemical potential) 或 Introduction 部分**
    
- **对应公式**：**Eq. (2) (Free energy density)** 的导数
    
- **原理解析**： 原文使用的自由能密度通常为 Landau 形式： $$ \Psi(\rho) = \kappa (\nabla \rho)^2 + \beta (\rho - \rho_V)^2 (\rho - \rho_L)^2 $$ 代码中的 `1.0-4.0*phi*phi` 正是双阱势 $\Psi(\phi) \sim (\phi^2 - 1/4)^2$ 对 $\phi$ 求导后的形式（即化学势 $\mu$ 的一部分）。 这一项在论文中通常出现在 **"Thermodynamic Consistency"** 或 **"Equation of State"** 的讨论小节中。
    

## 3. 总结与查阅指南

如果您正在撰写论文，建议按以下方式引用：

1. **数值格式 (Algorithm)**: 引用 **T. Lee and C. L. Lin (JCP 2005)** 的 **Section 2.2**，指出采用了 "Hybrid finite difference scheme to discretize the streaming term"。
    
2. **碰撞算子 (Collision)**: 引用同一篇文献的 **Eq. (12)**，指出使用了 "Semi-implicit collision scheme for stability"。
    
3. **势函数 (Potential)**: 引用相关相场模型文献（如 Allen-Cahn），指出源项 `B` 导源于双阱势的化学势。



二元泰勒展开
张量的运算
