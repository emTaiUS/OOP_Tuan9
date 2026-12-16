#include <iostream>
#include <string>

class VeBaoTang {
protected:
    int soVe;
    int giaVe;
public:
    VeBaoTang(int x, int y) : soVe(x), giaVe(y) {}

    int getSoVe() const {
        return soVe;
    }

    int getGiaVe() const {
        return giaVe;
    }

    virtual int thanhTien() const = 0;
    virtual std::string loai() const {
        return "ve";
    }

    virtual ~VeBaoTang() {}
    friend std::ostream& operator<<(std::ostream& os, const VeBaoTang& a);
};

std::ostream& operator <<(std::ostream&os,const VeBaoTang &a){
    os<<a.loai()<<":"<<a.thanhTien();
    return os ;
}
