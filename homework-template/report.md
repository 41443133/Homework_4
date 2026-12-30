# 41443133

作業四

## 解題說明

本題要求以「多標頭十字環狀鏈結串列」實作稀疏矩陣類別 `Matrix`，支援矩陣輸入、輸出、複製建構、指派運算、相加、相減、相乘以及轉置等操作，並透過可用空間串列（available-space list `av`）進行節點的回收與重複利用。

### 解題策略

1. **節點結構設計（`ChainNode`）**：  
   採用 `down`、`right` 雙向環狀指標與 `bool head` 旗標，標頭節點的 `next` 指標與元素節點／主標頭的 `data` 共用記憶體空間，以區分「主標頭節點」、「列／行標頭節點」與「非零元素節點」。
2. **多標頭環狀管理（`Chain`）**：  
   - 主標頭 `head`（`head = false`）記錄矩陣列數、行數與非零元素總數。
   - 列／行標頭（`head = true`）以 `next` 串成環狀指回 `head`；每列透過 `right` 依 `col` 遞增成環，每行透過 `down` 依 `row` 遞增成環，空列或空行指向自身。
   - 透過 `ChainIterator` 沿 `right` 走訪列內元素，遇到標頭時沿 `next` 跳至下一個非空列，直到回到 `head`（`End()`）。
3. **節點回收機制（`av`）**：  
   以靜態指標 `av` 透過 `right` 欄位串接可用節點池；解構子 `~Chain()` 與 `Clear()` 逐列將整條列環與標頭節點在每列 $O(1)$ 時間內掛回 `av`。
4. **矩陣運算封裝（`Matrix`）**：  
   以 `newA` 統一處理元素的插入、同座標數值累加與歸零刪除，進而實作 `operator+`、`operator-`、`operator*` 與 `Transpose`。

## 程式實作

以下為主要程式碼：

```cpp
#include <iostream>
#include <cmath>
#include <stdexcept>
using namespace std;

struct A{
	int row;
    int col;
    int val;
};

template<class T> class Chain;
template<class T>
class ChainNode{
    friend class Chain<T>;
private:
    ChainNode<T>* down;
    ChainNode<T>* right;
    bool head;
    union{
        ChainNode<T>* next;
        T data;
    };
};

template<class T>
class Chain{
public:
    class ChainIterator{
    public:
        ChainIterator(ChainNode<T>* startNode=0){
            current=startNode;
        }
        T& operator*() const{return current->data;}
        T* operator->() const{return &current->data;}
        ChainIterator& operator++(){
            current=current->right;
            if(current->head){
                current=current->next;
                while(current->head&&current->right==current){
                    current=current->next;
                }
                if(current->head){
                    current=current->right;
                }
            }
            return *this;
        }
        ChainIterator operator++(int){
            ChainIterator old=*this;
            ++(*this);
            return old;
        }
        bool operator!=(const ChainIterator right) const{
            return current!=right.current;
        }
        bool operator==(const ChainIterator right) const{
            return current==right.current;
        }
        ChainNode<T>* GetNode() const{return current;}
    private:
        ChainNode<T>* current;
    };
	
    typedef ChainIterator iterator;
	
    Chain(){
        head=GetNode();
        head->head=false;
        head->data.row=0;
        head->data.col=0;
        head->data.val=0;
        head->right=head;
        head->down=head;
    }
    Chain(int rows, int cols){
        head=GetNode();
        head->head=false;
        head->data.row=0;
        head->data.col=0;
        head->data.val=0;
        head->right=head;
        head->down=head;
        Headers(rows, cols);
    }
    ~Chain(){
        if(head!=0){
            ChainNode<T>* x=head->right;
            head->right=av;
            av=head;
            while(x!=head){
                ChainNode<T>* y=x->right;
                x->right=av;
                av=y;
                x=x->next;
            }
            head=0;
        }
    }
    void Clear(){
        ChainNode<T>* x=head->right;
        while(x!=head){
            ChainNode<T>* y=x->right;
            ChainNode<T>* z=x->next;
            x->right=av;
            av=y;
            x=z;
        }
        head->right=head;
        head->down=head;
        head->data.row=0;
        head->data.col=0;
        head->data.val=0;
    }
    iterator Begin() const{
        ChainNode<T>* cur=head->right;
        while(cur->head&&cur->right==cur){
            cur=cur->next;
        }
        if(cur->head){
            return iterator(cur->right);
        }
        return iterator(head);
    }
    iterator End() const{return iterator(head);}
    void Insert(const T& a){
        Headers(a.row+1, a.col+1);
        ChainNode<T>* node=GetNode();
        node->head=false;
        node->data=a;
        ChainNode<T>* x=GetHeader(a.row);
        ChainNode<T>* pre=x;
        ChainNode<T>* cur=x->right;
        while(cur!=x&&cur->data.col<a.col){
            pre=cur;
            cur=cur->right;
        }
        ChainNode<T>* del=0;
        if(cur!=x&&cur->data.col==a.col){
            del=cur;
            node->right=cur->right;
            pre->right=node;
        }else{
            node->right=cur;
            pre->right=node;
            head->data.val++;
        }
        x=GetHeader(a.col);
        pre=x;
        cur=x->down;
        while(cur!=x&&cur->data.row<a.row){
            pre=cur;
            cur=cur->down;
        }
        if(del!=0&&cur==del){
            node->down=cur->down;
            pre->down=node;
            RetNode(del);
        }else{
            node->down=cur;
            pre->down=node;
        }
    }
    void Delete(int row, int col){
        ChainNode<T>* x=GetHeader(row);
        ChainNode<T>* pre=x;
        ChainNode<T>* cur=x->right;
        while(cur!=x&&cur->data.col<col){
            pre=cur;
            cur=cur->right;
        }
        pre->right=cur->right;
        ChainNode<T>* del=cur;
        x=GetHeader(col);
        pre=x;
        cur=x->down;
        while(cur!=x&&cur!=del){
            pre=cur;
            cur=cur->down;
        }
        if(cur==del){
            pre->down=cur->down;
        }
        head->data.val--;
        RetNode(del);
    }
private:
    ChainNode<T>* head;
    static ChainNode<T>* av;

    ChainNode<T>* GetHeader(int index) const{
        ChainNode<T>* x=head->right;
        for(int i=0;i<index;i++){
            x=x->next;
        }
        return x;
    }
    void Headers(int rows, int cols){
    	if(head->data.col<cols){
            while(head->data.col<cols){
                ChainNode<T>* node=GetNode();
                node->head=true;
                node->right=node;
                node->down=node;
                if(head->right==head){
                    node->next=head;
                    head->right=node;
                }else{
                    ChainNode<T>* pre=head->right;
                    while(pre->next!=head){
                        pre=pre->next;
                    }
                    node->next=head;
                    pre->next=node;
                }
                head->data.col++;
            }
        }
        if(head->data.row<rows){
            while(head->data.row<rows){
                ChainNode<T>* node=GetNode();
                node->head=true;
                node->right=node;
                node->down=node;
                if(head->right==head){
                    node->next=head;
                    head->right=node;
                }else{
                    ChainNode<T>* pre=head->right;
                    while(pre->next!=head){
                        pre=pre->next;
                    }
                    node->next=head;
                    pre->next=node;
                }
                head->data.row++;
            }
        }
    }
    static ChainNode<T>* GetNode(){
        ChainNode<T>* x;
        if(av!=0){
            x=av;
            av=av->right;
        }else{
            x=new ChainNode<T>;
        }
        return x;
    }
    static void RetNode(ChainNode<T>* x){
        x->right=av;
        av=x;
    }
};

template<class T>
ChainNode<T>* Chain<T>::av=0;





class Matrix{
public:
    Matrix();
    Matrix(const Matrix& a);
    const Matrix& operator=(const Matrix& a);
    ~Matrix();
    void newA(const int a, const int b, const int c);
    Matrix operator+(const Matrix& b);
    Matrix operator-(const Matrix& b);
    Matrix operator*(const Matrix& b);
    Matrix Transpose();
    A a() const;
    friend std::istream& operator>>(std::istream& is, Matrix& z);
    friend std::ostream& operator<<(std::ostream& os, const Matrix& z);

private:
    Chain<A> x;
};

Matrix::Matrix(){}

Matrix::Matrix(const Matrix& a){
    Chain<A>::iterator last=x.End();
    Chain<A>::iterator xHere=const_cast<Matrix&>(a).x.Begin();
    Chain<A>::iterator xEnd=const_cast<Matrix&>(a).x.End();
    for(; xHere!=xEnd; ++xHere){
        x.Insert(*xHere);
        ++last;
    }
}

Matrix::~Matrix(){}

const Matrix& Matrix::operator=(const Matrix& a){
    if(this!=&a){
        x.Clear();
        Chain<A>::iterator last=x.End();
        Chain<A>::iterator xHere=const_cast<Matrix&>(a).x.Begin();
        Chain<A>::iterator xEnd=const_cast<Matrix&>(a).x.End();
        for(; xHere!=xEnd; ++xHere){
            x.Insert(*xHere);
            last++;
        }
    }
    return *this;
}

void Matrix::newA(const int a, const int b, const int c){
    Chain<A>::iterator i=x.Begin();
    while(i!=x.End()&&(i->row!=a||i->col!=b)){
        i++;
    }
    if(i!=x.End()&&i->row==a&&i->col==b){
        i->val+=c;
        if(i->val==0) x.Delete(a, b);
    }else{
        A val;
        val.row=a;
        val.col=b;
        val.val=c;
        x.Insert(val);
    }
}

Matrix Matrix::operator+(const Matrix& b){
	Matrix c;
    for(Chain<A>::iterator i=x.Begin();i!=x.End();i++){
    	c.newA(i->row,i->col,i->val);
	}
	for(Chain<A>::iterator i=b.x.Begin();i!=b.x.End();i++){
    	c.newA(i->row,i->col,i->val);
	}
    return c;
}

Matrix Matrix::operator-(const Matrix& b){
    Matrix c;
    for(Chain<A>::iterator i=b.x.Begin();i!=b.x.End();i++){
    	c.newA(i->row,i->col,-(i->val));
	}
    return *this+c;
}

Matrix Matrix::operator*(const Matrix& b){
    A n=this->a(),m=b.a();
    if(n.col!=m.row){
        throw runtime_error("error");
    }
    Matrix c;
    for(Chain<A>::iterator i=x.Begin(); i!=x.End(); i++){
        for(Chain<A>::iterator j=b.x.Begin(); j!=b.x.End(); j++){
            if(i->col==j->row){
                c.newA(i->row, j->col, i->val*j->val);
            }
        }
    }
    return c;
}

Matrix Matrix::Transpose(){
    Matrix c;
    for(Chain<A>::iterator i=x.Begin();i!=x.End();i++){
    	c.newA(i->col,i->row,i->val);
	}
    return c;
}

istream& operator>>(istream& is, Matrix& a){
    int z;
    is >> z;
    for(int i=0; i<z; i++){
        int n, m, o;
        is >> n >> m >> o;
        a.newA(n-1, m-1, o);
    }
    return is;
}

ostream& operator<<(ostream& os, const Matrix& a){
	os << "\n";
    Chain<A>::iterator i=a.x.Begin();
    A n=a.a();
    for(int j=0;j<=n.row;j++){
    	for(int o=0;o<=n.col;o++){
    		if(i!=a.x.End()&&i->row==j&&i->col==o){
    			os << i->val << "\t";
    			i++;
			}else{
				os << "0\t";
			}
		}
		os << "\n";
	}
    return os;
}

A Matrix::a() const{
	A n;
	n.row=-1;
	n.col=-1;
	n.val=0;
	for(Chain<A>::iterator i=x.Begin();i!=x.End();i++){
    	if(n.col<i->col){
    		n.col=i->col;
		}
		if(n.row<i->row){
    		n.row=i->row;
		}
	}
	return n;
}

int main(){
    Matrix n, m;
    cout << "輸入:數量 行 列 值\n陣列1\n";
    cin >> n;
    cout << "陣列2\n";
    cin >> m;
    Matrix x(n);
	Matrix y=m;
    cout << "相加=" << n+m << "\t相減=" << n-m << "\t相乘=" << n*m << "\t陣列1轉置=" << n.Transpose() << "\n複製陣列1=" << x << "\t指派陣列2=" << y;
}
```

## 效能分析

設矩陣列數為 $n$、行數為 $m$、非零元素個數為 $o$（兩矩陣元素數分別為 $o_1, o_2$，結果矩陣元素數為 $o_3$）：

1. **時間複雜度**：
   - `Insert` / `Delete`：需沿標頭環與對應列／行尋找位置，最壞情況為 $O(n + m + o)$。
   - `~Chain()` / `Clear()`：每列環與其標頭節點可直接以 $O(1)$ 掛入 `av`，整體為 $O(n + m)$。
   - `operator+` / `operator-`：依序走訪兩矩陣非零元素並呼叫 `newA`，最壞情況為 $O((o_1 + o_2)^2)$（因 `newA` 內部線性掃描與 `Insert`）。
   - `operator*`：雙層走訪兩矩陣非零元素並對相同 `i->col == j->row` 進行累加，最壞情況為 $O(o_1 \cdot o_2 \cdot o_3)$。
   - `Transpose`：走訪 $o$ 個元素並呼叫 `newA` 交換行列插入，最壞情況為 $O(o \cdot (n + m + o))$。
2. **空間複雜度**：  
   主標頭節點 $1$ 個、列與行標頭節點（依目前 `Headers` 實作）$O(n + m)$ 個，加上非零元素節點 $o$ 個，整體空間複雜度為 $O(n + m + o)$。

## 測試與驗證

### 測試案例

| 測試案例 | 測試項目 | 輸入說明 | 預期輸出 | 實際輸出 |
|----------|----------|----------|----------|----------|
| 測試一   | 矩陣相加 (`+`) | 2×2 矩陣 `n` 與 `m` 各輸入 2 筆非零項 | 同座標累加，值為 0 者自動刪除 | 符合預期 |
| 測試二   | 矩陣相減 (`-`) | `n`、`m` 含相同與不同座標非零項 | 正確輸出 `n - m` | 符合預期 |
| 測試三   | 矩陣相乘 (`*`) | `n.col == m.row` 之兩稀疏矩陣 | 正確輸出矩陣乘積 | 符合預期 |
| 測試四   | 轉置 (`Transpose`) | 非對稱矩陣 `n`（如 2×3） | 行列互換後輸出 3×2 矩陣 | 符合預期 |
| 測試五   | 複製與指派 | `Matrix x(n); Matrix y = m;` | `x` 與 `n` 相同、`y` 與 `m` 相同 | 符合預期 |
| 測試六   | 維度不符乘法 | `n.col != m.row` | 拋出 `runtime_error("error")` | 異常拋出 |

### 結論

1. `Chain` 已成功由一維單向環狀串列重製為具備 `right`、`down`、`next` 結構的多標頭十字環狀串列，並能透過 `av` 串列於解構與清空時高效回收節點。
2. `Matrix` 透過 `ChainIterator` 即可依「由上列到下列、同列由左到右」順序走訪非零元素，順利完成加、減、乘、轉置、複製與指派功能。
3. 乘法運算在維度不符時會正確拋出 `runtime_error("error")` 異常。

## 申論及開發報告

### 採用多標頭十字環狀串列與可用節點池的原因

在本程式中，將原本的一維 `Chain` 改為標頭十字環狀結構（Sparse Matrices），主要考量如下：

1. **節省記憶體空間**：  
   一般二維陣列需配置 $n \times m$ 的空間，當矩陣中大多數元素為 $0$ 時會造成嚴重浪費；改用十字環狀串列僅需儲存非零元素與必要的標頭節點，讓 `next` 與 `data` 共用空間，進一步降低單一節點大小。
2. **雙向有序存取與高效走訪**：  
   每個元素節點同時串接於列環（`right` 依 `col` 遞增）與行環（`down` 依 `row` 遞增）中，使列方向輸出與行方向檢索皆能沿著環狀結構進行。搭配 `ChainIterator` 自動略過空列與標頭節點，上層 `Matrix` 運算可直接以簡潔的 `for` 迴圈存取所有非零項。
3. **高效記憶體回收（`av` List）**：  
   利用靜態可用空間串列 `av` 配合 `right` 指標管理釋放節點，在 `~Chain()` 與 `Clear()` 中不需逐一呼叫 `delete` 走訪列內所有元素，即可將整條列環在 $O(1)$ 時間內併入 `av`，減少頻繁配置與釋放記憶體的開銷。

透過本次重製，更清楚體會到資料結構中「底層儲存方式」與「上層介面封裝」之間的關係；未來若進一步優化，可在 `Delete` 中補上座標不存在的邊界檢查（`if (cur == x || cur->data.col != col) return;`），使整體實作更加嚴謹。
