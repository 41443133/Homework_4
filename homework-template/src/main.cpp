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
