#include <iostream>
#include <string>
class VeBaoTang {
protected:
    int soVe;
    int giaVe;
public:
    VeBaoTang(int x, int y);
    int getSoVe() const;
    int getGiaVe() const;
    virtual int thanhTien() const = 0;
    virtual std::string loai() const;
    virtual ~VeBaoTang();
    friend std::ostream& operator<<(std::ostream& os, const VeBaoTang& a);
};


class GioVe {
private:
    VeBaoTang** ds;
    int soPhanTu;
public:
    GioVe() : ds(nullptr), soPhanTu(0) {} 
    GioVe(const GioVe&) = delete; 
    GioVe& operator=(const GioVe&) = delete;
    
    int size() const { return soPhanTu; }
    
    void them(VeBaoTang* p) {
        soPhanTu++;
        VeBaoTang** ds2=new VeBaoTang*[soPhanTu];
        for (int i = 0; i < soPhanTu-1; i++) {
            ds2[i] = ds[i] ;
        }
        ds2[soPhanTu-1]=p;
        delete[] ds;
        ds=ds2;
    }
    
    VeBaoTang* operator[](int i) const {
        return ds[i];
    }

    int tongTien() const {
        int res=0;
        for (int i=0;i<soPhanTu;i++){
            res+=ds[i]->thanhTien();
        }
        return res;
    }
    int demLoai(const std::string& ten) const {
        int res=0;
        for (int i=0;i<soPhanTu;i++){
            if(ds[i]->loai()==ten){
                res++;
            }
        }
        return res;
    }
    ~GioVe() { 
        for (int i=0;i<soPhanTu;i++){
            delete ds[i];
        }
        delete []ds;
    }
};
