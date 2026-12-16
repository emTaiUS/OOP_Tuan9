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

class VeThuong : public VeBaoTang {
public:
    VeThuong(int x, int y) : VeBaoTang(x,y) {}
    int thanhTien() const override { return soVe*giaVe; }
    std::string loai() const override { return "thuong"; }
};

class VeHuongDan : public VeBaoTang {
public:
    VeHuongDan(int x, int y) : VeBaoTang(x,y) {}
    int thanhTien() const override {  return soVe*giaVe+7*soVe; }
    std::string loai() const override { return "huongdan"; }
};

