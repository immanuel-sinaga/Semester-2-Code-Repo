<?php
    $svr = "localhost";
    $uname = "root";
    $pwd = "B1nus";
    $db = "lc75";
    $conn = new mysqli($svr, $uname, $pwd, $db);

    $vkode = $_GET['kode'];
    $vbarang = $_GET['barang'];
    $vjumlah = $_GET['jumlah'];

    $sql = "INSERT INTO tbarang (kode, barang, jumlah) VALUES ('$vkode', '$vbarang', '$vjumlah')";

    if ($conn->query($sql) == TRUE) {
        echo "New record created succesfully";
    };

    $conn->close();
    ?>
    <!-- print($vkode);
    print($vbarang);
    print($vjumlah); -->