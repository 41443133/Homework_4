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
    T data;
    ChainNode<T>* link;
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
            current=current->link;
            return *this;
        }
        ChainIterator operator++(int){
            ChainIterator old=*this;
            current=current->link;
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
        head->link=head;
    }
    ~Chain(){
        if(head!=0){
            ChainNode<T>* second=head->link;
            head->link=av;
            av=second;
            head=0;
        }
    }
    void Clear(){
        if(head->link!=head){
            ChainNode<T>* last=head->link;
            while(last->link!=head){
                last=last->link;
            }
            last->link=av;
            av=head->link;
            head->link=head;
        }
    }
    iterator Begin() const{return iterator(head->link);}
    iterator End() const{return iterator(head);}
    void InsertAfter(iterator pos, const T& e){
        ChainNode<T>* p=pos.GetNode();
        ChainNode<T>* node=GetNode();
        node->data=e;
        node->link=p->link;
        p->link=node;
    }
    void DeleteAfter(iterator pos){
        ChainNode<T>* p=pos.GetNode();
        ChainNode<T>* temp=p->link;
        if(temp!=head){
            p->link=temp->link;
            RetNode(temp);
        }
    }
private:
    ChainNode<T>* head;
    static ChainNode<T>* av;

    static ChainNode<T>* GetNode(){
        ChainNode<T>* x;
        if(av!=0){
            x=av;
            av=av->link;
        }else{
            x=new ChainNode<T>;
        }
        return x;
    }
    static void RetNode(ChainNode<T>* x){
        x->link=av;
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
        x.InsertAfter(last, *xHere);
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
            x.InsertAfter(last, *xHere);
            last++;
        }
    }
    return *this;
}

void Matrix::newA(const int a, const int b, const int c){
    Chain<A>::iterator pre=x.End();
    Chain<A>::iterator i=x.Begin();
    while(i!=x.End()&&i->row==a){
        pre=i;
        i++;
    }
    while(i!=x.End()&&i->col>b){
        pre=i;
        i++;
    }
    if(i!=x.End()&&i->row==a&&i->col==b){
        i->val+=c;
        if(i->val==0) x.DeleteAfter(pre);
    }else{
        A val;
        val.row=a;
        val.col=b;
        val.val=c;
        x.InsertAfter(pre, val);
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
    for(Chain<A>::iterator i=x.Begin();i!=x.End();i++){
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
        a.newA(n, m, o);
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
