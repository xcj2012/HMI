#!/bin/bash
#SAVEIFS=$IFS
#IFS=$(echo -en "\n\b")


########################################### END FUNCTION #########################################


########################################### START MAIN ###########################################

rm -rf "/usr/updata/file"
mkdir "/usr/updata/file"
rm -f /usr/updata/UpdataTree
rm -f /usr/local/iamalive
rm -f /usr/local2/iamalive
rm -f /usr/updata/done
tar -xzvf /usr/updata/updata.tar.gz -C /usr/updata

if [ -e "/usr/updata/file/delall" ]
  then
    if [ -e /mnt/mmcblk1p6 ]
     then
        rm -rf "/mnt/mmcblk1p6/usr/local/mimic" 
        mkdir "/mnt/mmcblk1p6/usr/local/mimic"
        rm -rf "/mnt/mmcblk1p6/usr/local2/mimic" 
        mkdir "/mnt/mmcblk1p6/usr/local2/mimic"
        rm -rf "/usr/mmcblk1p7/usr/local/mimic" 
        mkdir "/usr/mmcblk1p7/usr/local/mimic"
        rm -rf "/usr/mmcblk1p7/usr/local2/mimic" 
        mkdir "/usr/mmcblk1p7/usr/local2/mimic" 
     else
        rm -rf "/mnt/mmcblk1p7/usr/local/mimic" 
        mkdir "/mnt/mmcblk1p7/usr/local/mimic"
        rm -rf "/mnt/mmcblk1p7/usr/local2/mimic" 
        mkdir "/mnt/mmcblk1p7/usr/local2/mimic"
        rm -rf "/usr/mmcblk1p6/usr/local/mimic" 
        mkdir "/usr/mmcblk1p6/usr/local/mimic"
        rm -rf "/usr/mmcblk1p6/usr/local2/mimic" 
        mkdir "/usr/mmcblk1p6/usr/local2/mimic" 
     fi
fi 
       
if [ -e "/usr/updata/file/updatafile" ]
  then
    sh /usr/updata/updatafile.sh
fi

if [ -e "/usr/updata/file/delfile" ]
  then
    sh /usr/updata/del.sh
fi




#IFS=$SAVEIFS
