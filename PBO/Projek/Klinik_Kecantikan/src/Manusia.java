/*
Tugas Kelompok PBO 2026

Anggota Kelompok : 
An Al Rivaldi		    (24060124120030)
Devano Trestanto		(24060124140149)
Raffie Aditya Akbar	    (24060124130054)	
Saburo Rafqi Hidayat	(24060124140196)
Syuraih Umar Khotthob 	(24060124130092)

*/

public abstract class Manusia {
    /* Atribut */
    protected String namaLengkap;
    protected String noHp;
    protected String alamat;

    /* Method */
    // Konstruktor tanpa parameter
    public Manusia(){
        this.namaLengkap = "";
        this.noHp = "";
        this.alamat = "";
    }

    public Manusia(String nama, String no, String almt){
        assert nama != null && !nama.trim().isEmpty() : "Nama tidak boleh kosong";
        
        this.namaLengkap = nama;
        this.noHp = no;
        this.alamat = almt;
    }

    // Selektor dan Mutator namaLengkap
    public String getNamaLengkap(){
        return namaLengkap;
    }

    public void setNamaLengkap(String nama){
        this.namaLengkap = nama;
    }

    // Selektor dan Mutator noHp
    public String getNoHp(){
        return noHp;
    }

    public void setNoHp(String no){
        this.noHp = no;
    }

    // Selektor dan Mutator alamat
    public String getAlamat(){
        return alamat;
    }

    public void setAlamat(String almt){
        this.alamat = almt;
    }

    // Abstract Method
    public abstract void printInfo();
}
