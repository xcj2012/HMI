#!/bin/bash
SAVEIFS=$IFS
IFS=$(echo -en "\n\b")

export TSLIB_ROOT=/usr/local/tslibtest
export TSLIB_TSDEVICE=/dev/input/event2
export QWS_MOUSE_PROTO=tslib:/dev/input/event2
export TSLIB_CALIBFILE=$TSLIB_ROOT/etc/pointercal   
export TSLIB_CONFFILE=$TSLIB_ROOT/etc/ts.conf    
export TSLIB_PLUGINDIR=$TSLIB_ROOT/lib/ts  
export TSLIB_FBDEVICE=/dev/fb0   
export TSLIB_CONSOLEDEVICE=none   
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:$TSLIB_ROOT/lib
export TSLIB_CALIBFILE_DEVIATION=100

n=1
arr=("0")

########################################### START SETTING AREA #######################################
#Set the maximum number of retries 
MAXRETRYTIMES=5
#Set the backup folders
backupfolder="/usr/updata/local2back"
#Set the MaxWaiteTime
maxwaitetime=20
########################################### END SETTING AREA #######################################



function prints()
{
    if [ $n -lt 5 ]
      then
        arr[$n]=$1
        #echo "n="$n
        #echo "arr[ n ]="${arr[ $n ]}
       for ii in $(seq 1 $n)
        do
         /usr/local/tslibtest/bin/ts_calibrate -s ${arr[$ii]} $ii
       done
        n=$[n+1]
        
    else
       for ii in $(seq 1 3)
        do
         arr[ $ii ]=${arr[$ii+1]}
       done
       arr[ 4 ]=$1
       for ii in $(seq 1 4)
        do
         /usr/local/tslibtest/bin/ts_calibrate -s ${arr[$ii]} $ii
       done
   fi  
}







########################################### START FUNCTION #########################################
#程序原则：升级时所有文件操作均不在/usr/local文件夹内进行。当保证能启动后再进行其他操作
####################################################################################################
#程序功能 检查升级文件是否均在目录内，并且保证MD5值一致
#返回值      10 通过
#         11 不通过
#
#########################################################
function check_updata_file(){

for element in `cat /usr/updata/UpdataTree|awk '{print $0}'`
    do  
#计算升级文件的地址
      tmp=${element#*"updata/file"}
      UpdataFile_src="/usr/updata/file$tmp"
#判断升级文件是否存在，如果不存在则报错
        if [ ! -e $UpdataFile_src ]
        then 
            echo "Updata File" $UpdataFile_src" is NOT exist !!"
            prints "Updata File $UpdataFile_src is NOT exist !!"
            return 12
        else
#计算升级文件的MD5
        grepmd5=$(md5sum $UpdataFile_src |awk '{print $1}')
        #checkmd5A=$(cat "/usr/updata/UpdataTree" |grep $grepmd5"        "$UpdataFile_src)  
        checkmd5A=$(cat "/usr/updata/UpdataTree" |grep $element)             
        checkmd5=${checkmd5A%%"	"*}   
#如果MD5正确则判定升级文件没问题
        if [ x$grepmd5 != x$checkmd5 ]
          then
            echo $TheMD5File
            echo "Check Updata File : MD5 of Updata File Check err!!" $UpdataFile_src
            prints "Check Updata File : MD5 of Updata File Check err!! $UpdataFile_src"
            return 11
          else
            echo "Check Updata File : PASS" $UpdataFile_src
            prints "Check Updata File : PASS $UpdataFile_src"
          fi
        fi  
    done
 return 10
}
####################################
#程序功能 单文件升级
#返回值      20   升级成功
#         21   升级失败
#
####################################
function updata_and_check_one_file(){
#提取待升级的文件
   UpdataFile=$1
#生成源文件地址
   UpdataFile_src="/usr/updata/file${UpdataFile#*"$2"}"

#生成目的文件地址
   UpdataFile_dst=$1
   Updatafolder_dst=${UpdataFile_dst%"/"*}"/"
   if [ ! -d $Updatafolder_dst ]
      then 
        mkdir -p $Updatafolder_dst
   fi


#生成目的文件备份地址
   UpdataFile_dst_back="/usr/updata/local2back"$2${UpdataFile_src#*"updata/file"}".back"


#生成目的备份文件夹地址
   tmp=${UpdataFile_src#*"updata/file"}
   tmp=${tmp%/*}  
   Updatafolder_dst_back="/usr/updata/local2back"$2$tmp"/"


#如果目的备份文件夹不存在，首先创建它
if [ ! -d $Updatafolder_dst_back ]
   then 
        mkdir -p $Updatafolder_dst_back
fi

if [ ! -d $Updatafolder_dst_back ]
   then 
        mkdir -p $Updatafolder_dst_back
fi


#如果目的文件存在那么先备份
if [ -e $UpdataFile_dst ] 
     then
#第一步：计算待升级文件MD5，保证出错回滚时正确
      backup_file_md5=$(md5sum $UpdataFile_dst |awk '{print $1}')

#第二步：拷贝待升级文件到目的备份文件夹，不用移动命令以防止移动出错
      cp $UpdataFile_dst $UpdataFile_dst_back
      if [ $? != "0" ]
       then 
         echo "Updata File:Backup File err" $UpdataFile_dst
         prints "Updata File:Backup File err $UpdataFile_dst"
         return 25
       fi
#第三步：计算备份文件的MD5保证拷贝的文件正确
     backup_backfile_md5=$(md5sum $UpdataFile_dst_back |awk '{print $1}')
     if [ x$backup_file_md5 != x$backup_backfile_md5 ]
      then
        echo "Updata File:Backup File check err" $UpdataFile_dst
        prints "Updata File:Backup File check err $UpdataFile_dst"
        return 24
      fi
#第四步：删除待升级的文件     
     rm -f $UpdataFile_dst
     if [ $? != "0" ]
       then 
         echo "Updata File:Delete Old File Err" $UpdataFile_dst
         prints "Updata File:Delete Old File Err $UpdataFile_dst"
         return 23
       fi
#更新BackupStatus文件，里面存有备份完毕的文件的MD5和路径
     if [ ! -e /usr/updata/BackupStatus ]
      then 
        touch /usr/updata/BackupStatus
     fi
     tmp=$(cat /usr/updata/BackupStatus |grep $backup_file_md5"	"$UpdataFile_dst|awk '{print $1}')
     if [ x$tmp == x ]
       then
         echo $backup_file_md5"	"$UpdataFile_dst >> /usr/updata/BackupStatus
      fi
fi
#正式更新文件
     cp -p $UpdataFile_src $UpdataFile_dst

     if [ $? != "0" ]
       then 
         echo "Updata File:New File Not Be Copied" $UpdataFile_dst
         prints "Updata File:New File Not Be Copied $UpdataFile_dst"
         return 22
       fi

    
#计算新文件的MD值
        grepmd5=$(md5sum $UpdataFile_src |awk '{print $1}')
        checkmd5=$(cat "/usr/updata/UpdataTree" |grep $grepmd5"	"$UpdataFile_src|awk '{print $1}' )


#如果updata/md5文件夹相应位置存在以该MD5命名的文件，则判定升级成功，如果不存在则判定失败
   if [ x$grepmd5 != x$checkmd5 ]
     then
       echo "Updata File:MD5 of New File Check err" $UpdataFile_dst
       prints "Updata File:MD5 of New File Check err $UpdataFile_dst"
       return 21
     else
       echo "Updata File:Successful" $UpdataFile_dst
       prints "Updata File:Successful $UpdataFile_dst"
       return 20
     fi
return 0
}



####################################
#程序功能 回滚单文件
#返回值      10   回滚成功
#         11   回滚检查失败
#         12   回考文件时失败
#
####################################
function roll_back_one_file(){
#提取待升级的文件
   UpdataFile=$1
#生成源文件地址
   UpdataFile_src="/usr/updata/local2back"$2${UpdataFile#*"$2"}".back"
#生成目的文件地址
   UpdataFile_dst=$2${UpdataFile#*"$2"}

if [ -e $UpdataFile_dst ]
 then
     rm -f $UpdataFile_dst
     if [ $? != "0" ]
       then 
         echo "Roll Back File:Delete File Err" $UpdataFile_dst
         prints "Roll Back File:Delete File Err $UpdataFile_dst"
         return 13
       fi
 fi


      cp $UpdataFile_src $UpdataFile_dst
      if [ $? != "0" ]
       then 
         echo "Copy Roll Back File err" $UpdataFile_dst
         prints "Copy Roll Back File err $UpdataFile_dst"
         return 12
       fi
#检查回滚完毕的文件是否正确
     roll_back_file_md5=$(md5sum $UpdataFile_dst |awk '{print $1}')

     checkmd5=$(cat /usr/updata/BackupStatus |grep $roll_back_file_md5"	"$UpdataFile_dst|awk '{print $1}' )

     if [ x$roll_back_file_md5 != x$checkmd5 ]
      then
        echo "Check Roll Back File err" $UpdataFile_dst
        prints "Copy Roll Back File err $UpdataFile_dst"
        return 11
      fi

return 10
}

#########################################################
#程序功能 升级重试
#返回值      updata_and_check_one_file()函数的返回值
#
#########################################################
function retry_updata_file(){
#在最大重试次数内如果成功，停止程序并返回成功


  for i in `seq 1 $MAXRETRYTIMES`
   do

      updata_and_check_one_file $1 $2
      retry_status=$?
        if [ x$retry_status == x"20" ]
         then
          return $retry_status
         fi
   done
  return $retry_status
}

function roll_back_file(){
for element in `cat /usr/updata/BackupStatus|awk '{print $2}'`
    do  

       if [ x$element == x"/usr/updata/file/Devices/KF1300/1300"]
        then

              $element="/usr/updata/file/Devices/KF1300/1300 - last"
        fi

        roll_back_one_file $element $2
        check_one_file=$?

        if [ x$check_one_file == x"10" ]
          then
            echo "roll back file success "$element
            prints "roll back file success $element"
          else
            echo "roll back file FAIL! "$element
            prints "roll back file FAIL! $element"
          fi 

    done

}


#########################################################
#程序功能     按/usr/updata/updatatree文件升级
#返回值      无
#
#########################################################





function updata_by_updatatree(){
#从升级树内提取待升级的文件
    for element in `cat /usr/updata/UpdataTree|awk '{print $0}'`
    do  

        file_dst=$1${element#*"updata/file"}


        updata_and_check_one_file $file_dst $1
        check_one_file=$?
#如果单个文件升级成功，将状态写入UpdataStatus文件
        if [ x$check_one_file == x"20" ]
          then
            echo "success	"$file_dst >> /usr/updata/UpdataStatus
            
            #echo $(cat /usr/updata/UpdataStatus | tail -n 1 |awk '{print $2}'`)
          fi 
#如果单个文件升级失败，运行升级重试函数，如果重试后依然未成功，报告升级失败并回滚文件
        if [ x$check_one_file != x"20" ]
          then
            retry_updata_file $file_dst $1
            retry_status2=$?
            if [ x$retry_status2 == x"20" ]
             then
              echo "success	"$file_dst >> /usr/updata/UpdataStatus
              
            fi
            if [ x$retry_status2 == x"21" ]
             then
              echo "Updata File:MD5 of New File Check err	"$file_dst >> /usr/updata/UpdataStatus
              roll_back_file $file_dst $1
              exit
            fi
            if [ x$retry_status2 == x"22" ]
             then
              echo "Updata File:New File Not Be Copied	"$file_dst >> /usr/updata/UpdataStatus
              roll_back_file $file_dst $1
              exit
            fi
            if [ x$retry_status2 == x"23" ]
             then
              echo "Updata File:Delete Old File Err	"$file_dst >> /usr/updata/UpdataStatus
              roll_back_file $file_dst $1
              exit
            fi
            if [ x$retry_status2 == x"24" ]
             then
              echo "Updata File:Check Backup File err	"$file_dst >> /usr/updata/UpdataStatus
              roll_back_file $file_dst $1
              exit
            fi
            if [ x$retry_status2 == x"25" ]
             then
              echo "Updata File:Backup File err	"$file_dst >> /usr/updata/UpdataStatus
              roll_back_file $file_dst $1
              exit
            fi
          fi 
    done
}
#########################################################
#程序功能     升级其他三个路径
#返回值      无
#
#########################################################

function updata_remaining_folders()
{
if [ -d /mnt/mmcblk1p6 ]
then 

 echo
 echo "Upgrade Backup file"
 echo
 prints "Upgrade Backup file"


      updata_by_updatatree  /mnt/mmcblk1p6/usr/local 

      updata_by_updatatree  /usr/mmcblk1p7/usr/local 

      updata_by_updatatree  /usr/mmcblk1p7/usr/local2

 killall -9 "dcp3"
 killall -9 "qtTiny.sh"
 killall -9 "recovery.sh"
 killall -9 "recoverymode"
 sleep 5
 umount -fl /usr/local
 if [ x$? != x0 ]
  then 
   echo "FAIL when umount /usr/local"
   prints "FAIL when umount /usr/local"
 fi
 mount --bind /mnt/mmcblk1p6/usr/local /usr/local
 if [ x$? != x0 ]
  then 
   echo "FAIL mount /mnt/mmcblk1p6/usr/local to /usr/local"
   prints "FAIL mount /mnt/mmcblk1p6/usr/local to /usr/local"
 fi
 touch /usr/updata/step2done
 cd /usr/local
    ./qtTiny.sh &

 fi


if [ -d /mnt/mmcblk1p7 ]
 then 

 echo
 echo "Upgrade Backup file"
 echo
 prints "Upgrade Backup file"

      updata_by_updatatree  /mnt/mmcblk1p7/usr/local 

      updata_by_updatatree  /usr/mmcblk1p6/usr/local  

      updata_by_updatatree  /usr/mmcblk1p6/usr/local2


 killall -9 "dcp3"
 killall -9 "qtTiny.sh"
 killall -9 "recovery.sh"
 killall -9 "recoverymode"
 sleep 5
 umount -fl /usr/local

 if [ x$? != x0 ]
  then 
   echo "FAIL when umount /usr/local"
   prints "FAIL when umount /usr/local"
 fi

 mount --bind /mnt/mmcblk1p7/usr/local /usr/local

 if [ x$? != x0 ]
  then 
   echo "FAIL mount /mnt/mmcblk1p7/usr/local  to /usr/local"
   prints "FAIL mount /mnt/mmcblk1p7/usr/local  to /usr/local"
 fi
 touch /usr/updata/step2done
 cd /usr/local
   ./qtTiny.sh &

fi

}
########################################### END FUNCTION #########################################


########################################### START MAIN ###########################################

#rm -rf "/usr/updata/file/*"
#rm -f "/usr/updata/UpdataTree"
#tar -xzvf /usr/updata/updata.tar.gz -C /usr/updata

date -s "2030-1-01 0:0:00"


echo
echo "Checking Files received"
echo
 prints "Checking Files received"
   check_updata_file
if [ x$? != x10 ]
 then
     echo
     echo "Check Updata File ERR"
     echo
 prints "Check Updata File ERR"
    exit
fi
#Processing temporary folders and status files
if [ ! -d $backupfolder ]
   then 
        mkdir $backupfolder
   else
       rm -rf $backupfolder
        mkdir $backupfolder
fi
if [ -e /usr/updata/UpdataStatus ]
  then 
    mv /usr/updata/UpdataStatus /usr/updata/UpdataStatusbak
fi
if [ -e /usr/updata/BackupStatus ]
  then 
    mv /usr/updata/BackupStatus /usr/updata/BackupStatusbak
fi

echo
echo "Upgrade Files according updatatree"
echo
prints "Upgrade Files according updatatree"
     updata_by_updatatree /usr/local2 
sync


if [ -e /usr/updata/don ]
then 
 echo
 echo "FAIL because DCP3 CRASH"
 echo
 roll_back_file / /usr/local2
 rm -f /usr/updata/done
 
else

  killall -9 "dcp3"
  killall -9 "qtTiny.sh"
  killall -9 "recovery.sh"
  killall -9 "recoverymode"
  sleep 3
echo
echo "umount /usr/local"
echo
 prints "umount /usr/local"
  umount -fl /usr/local
  if [ x$? != x0 ]
   then
     echo
     echo "FAIL to umount /usr/local" 
     echo
     prints "FAIL to umount /usr/local"
  fi

   if [ -e /mnt/mmcblk1p6 ]
    then 
      echo
      echo "mount /mnt/mmcblk1p6/usr/local2 to /usr/local"
      echo
      prints "mount /mnt/mmcblk1p6/usr/local2 to /usr/local"
        mount --bind /mnt/mmcblk1p6/usr/local2 /usr/local
      if [ x$? != x0 ]
        then
          echo
          echo "FAIL to Switch Active Folder" 
          echo
          prints "FAIL to Switch Active Folder"
          cd /usr/local
            ./qtTiny.sh &
        exit
      else
         echo
         echo "Success to Switch Active Folder" 
         echo
         prints "Success to Switch Active Folder"
         touch /usr/updata/step1done
          cd /usr/local
          ./qtTiny.sh &
        if [ x$? == x0 ]
         then 
          echo 1 > /usr/updata/done
          temp=$maxwaitetime
          for i in $(seq 1 $maxwaitetime) 
           do   
            let  temp-=1                                                                                  
             /usr/local/tslibtest/bin/ts_calibrate -s "The upgrade will continue "$temp"s later" 1
             sleep 1  
           done
          #sleep $maxwaitetime
          rm -f /usr/updata/done

          #if [ ! -e /usr/local/iamalive ]
           #then
           #   roll_back_file / /usr/local2 
           #   echo "FAIL because NO iamalive"
           #   prints "FAIL because NO iamalive"
          #    reboot
          #    exit
          # fi
          # rm -f /usr/local/iamalive

          updata_remaining_folders
         else
          echo 
          echo "FAIL to start DCP3"
          prints "FAIL to start DCP3"
          echo
        fi
     fi
   fi

   if [ -e /mnt/mmcblk1p7 ]
    then 
      echo
      echo "mount /mnt/mmcblk1p7/usr/local2 to /usr/local"
      prints "mount /mnt/mmcblk1p7/usr/local2 to /usr/local"
      echo
     mount --bind /mnt/mmcblk1p7/usr/local2 /usr/local
      if [ x$? != x0 ]
     then
      echo
      echo "FAIL to Switch Active Folder" 
      prints "FAIL to Switch Active Folder" 
      echo
      cd /usr/local
      ./qtTiny.sh &
      exit
     else
       echo
       echo "Success to Switch Active Folder" 
       prints "Success to Switch Active Folder" 
       echo
       touch /usr/updata/step1done
       cd /usr/local
      ./qtTiny.sh &
      if [ x$? == x0 ]
        then 
          echo 1 > /usr/updata/done
          temp2=$maxwaitetime
          for i in $(seq 1 $maxwaitetime) 
           do                                                                                              
            let  temp2-=1                                                                                  
             /usr/local/tslibtest/bin/ts_calibrate -s "The upgrade will continue "$temp2"s later" 1
             sleep 1                                                                                
           done   
          #sleep $maxwaitetime
          rm -f /usr/updata/done

         # if [ ! -e /usr/local/iamalive ]
         #  then
          #    roll_back_file / /usr/local2 
          #    echo "FAIL because NO iamalive"
          #    prints "FAIL because NO iamalive"
          #    reboot
          #    exit
          # fi
          # rm -f /usr/local/iamalive

          updata_remaining_folders
        else
          echo 
          echo "FAIL to start DCP3"
          prints "FAIL to start DCP3"
          echo
        fi
     fi
fi
 
fi



exit
########################################### END MAIN ###########################################

IFS=$SAVEIFS
