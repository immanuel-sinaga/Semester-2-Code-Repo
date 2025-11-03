function luasLingkaran (r){
    pi = 22/7
    luas = r * r *pi
    return luas
}

function luasPersegiPanjang(p, l){
    luas = p * l
    return luas
}

function tampil(){
    tjari = document.getElementById("tjari").value
    document.write("Luas lingkaran adalah ", luasLingkaran(tjari))
}

// document.write("<br>Luas  Persegi Panjang adalah ", luasPersegiPanjang(4, 5))