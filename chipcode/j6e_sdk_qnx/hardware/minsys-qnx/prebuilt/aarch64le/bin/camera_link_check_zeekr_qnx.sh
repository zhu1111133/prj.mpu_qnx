gpio_debug -g 461 0 0 > /dev/null 2>&1
gpio_debug -g 510 0 0 > /dev/null 2>&1
gpio_debug -g 503 0 0 > /dev/null 2>&1
sleep 0.1

gpio_debug -g 461 0 1 > /dev/null 2>&1
gpio_debug -g 510 0 1 > /dev/null 2>&1
gpio_debug -g 503 0 1 > /dev/null 2>&1
sleep 0.1

#POC Disable
i2ctransfer -f -y 0 w3@0x70 0x00  0x01  0x00   # Des0 Sensor POC Disable
i2ctransfer -f -y 1 w3@0x75 0x00  0x01  0x00   # Des1 Sensor POC Disable
i2ctransfer -f -y 2 w3@0x76 0x00  0x01  0x00   # Des2 Sensor POC Disable

sleep 1

#POC Enable
i2ctransfer -f -y 0 w3@0x70 0x00  0x01  0x0b   # Des0 Sensor POC Eanble
i2ctransfer -f -y 1 w3@0x75 0x00  0x01  0x0F   # Des1 Sensor POC Eanble`
i2ctransfer -f -y 2 w3@0x76 0x00  0x01  0x0F   # Des2 Sensor POC Eanble

sleep 1

#Sensor I2C2 Eable
i2ctransfer -f -y 2 w3@0x42 0x00  0x00  0x86
i2ctransfer -f -y 2 w3@0x29 0x00  0x03  0xaa
i2ctransfer -f -y 2 w3@0x43 0x00  0x44  0x22
i2ctransfer -f -y 2 w3@0x43 0x00  0x45  0x6c
i2ctransfer -f -y 2 w3@0x43 0x00  0x42  0xa2
i2ctransfer -f -y 2 w3@0x43 0x00  0x43  0x00
i2ctransfer -f -y 2 w3@0x43 0x00  0x02  0x43
i2ctransfer -f -y 2 w3@0x43 0x03  0x08  0x64
i2ctransfer -f -y 2 w3@0x43 0x03  0x11  0x40
i2ctransfer -f -y 2 w3@0x43 0x03  0x18  0x6c
i2ctransfer -f -y 2 w3@0x43 0x03  0x83  0x00
i2ctransfer -f -y 2 w3@0x43 0x05  0x70  0x0c
i2ctransfer -f -y 2 w3@0x43 0x03  0xf0  0x59
i2ctransfer -f -y 2 w3@0x43 0x03  0xf1  0x09
i2ctransfer -f -y 2 w3@0x43 0x00  0x03  0x03
i2ctransfer -f -y 2 w3@0x43 0x00  0x06  0xb0
i2ctransfer -f -y 2 w3@0x43 0x02  0xd3  0x90
i2ctransfer -f -y 2 w3@0x43 0x00  0x01  0x04

sleep 1



echo "                          "
echo "--------------------------------------------------------------------------------"
echo "                          "

######################################     check X3J-J8 start   #########################################
result=$(i2ctransfer -f -y 2 w2@0x29 0x00 0x0D r1 2>&1)
if [ "$result" = "Error: i2c2 addr29 read failed" ]; then
  echo "J8 解串器异常,请联系硬件同事更换"
else
  i2ctransfer -f -y 2 w3@0x29 0x00  0x03  0xFE   #Link A Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x29 0x00  0x1A  r1 2> /dev/null)   #Read Link A Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x36 0x9C 0x95 r1 2> /dev/null)
    if [ "$result" = "0x01" ]; then
      echo "J8 Link A success"
    else
      echo "J8 Link A 连接不匹配:"
      echo "当前摄像头为后视摄像头,请替换为环视摄像头"
    fi
  else
    link_vol=$(i2cget -f -y 2 0x76 0x0C)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 2 0x76 0x10)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x10)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x10)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J8 Link A 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  2.若当前连接摄像头为OVX3J, 请替换其他OVX3J摄像头或者检查线束连接情况"
      else
        echo "J8 Link A 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  3.若有必要, 请替换其他OVX3J摄像头或者线束尝试恢复"
      fi
    else
      echo "J8 Link A 电压偏小,请联系硬件同事检查摄像头供电情况"
  fi
fi

  echo "                          "

  #enable Link B remote channel
  i2ctransfer -f -y 2 w3@0x29 0x00  0x03  0xFB   #Link B Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x29 0x00  0x0A  r1 2> /dev/null)   #Read Link B Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x36 0x9C 0x95 r1 2> /dev/null)
    if [ "$result" = "0x01" ]; then
      echo "J8 Link B success"
    else
      echo "J8 Link B 连接不匹配:"
      echo "当前摄像头为后视摄像头,请替换为环视摄像头"
    fi
  else
    link_vol=$(i2cget -f -y 2 0x76 0x0E)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 2 0x76 0x12)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x12)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x12)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J8 Link B 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  2.若当前连接摄像头为OVX3J, 请替换其他OVX3J摄像头或者检查线束连接情况"
      else
        echo "J8 Link B 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  3.若有必要, 请替换其他OVX3J摄像头或者线束尝试恢复"
      fi
    else
      echo "J8 Link B 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link C remote channel
  i2ctransfer -f -y 2 w3@0x29 0x00  0x03  0xEF   #Link C Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x29 0x00  0x0B  r1 2> /dev/null)   #Read Link C Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x36 0x9C 0x95 r1 2> /dev/null)
    if [ "$result" = "0x01" ]; then
      echo "J8 Link C success"
    else
      echo "J8 Link C 连接不匹配:"
      echo "当前摄像头为后视摄像头,请替换为环视摄像头"
    fi
  else
    link_vol=$(i2cget -f -y 2 0x76 0x0F)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 2 0x76 0x11)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x11)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x11)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J8 Link C 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  2.若当前连接摄像头为OVX3J, 请替换其他OVX3J摄像头或者检查线束连接情况"
      else
        echo "J8 Link C 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  3.若有必要, 请替换其他OVX3J摄像头或者线束尝试恢复"
      fi
    else
      echo "J8 Link C 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link D remote channel
  i2ctransfer -f -y 2 w3@0x29 0x00  0x03  0xBF   #Link D Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x29 0x00  0x0C  r1 2> /dev/null)   #Read Link D Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x36 0x9C 0x95 r1 2> /dev/null)
    if [ "$result" = "0x01" ]; then
      echo "J8 Link D success"
    else
      echo "J8 Link D 连接不匹配:"
      echo "当前摄像头为后视摄像头,请替换为环视摄像头"
    fi
  else
    link_vol=$(i2cget -f -y 2 0x76 0x0D)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 2 0x76 0x13)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x13)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 2 0x76 0x13)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J8 Link D 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  2.若当前连接摄像头为OVX3J, 请替换其他OVX3J摄像头或者检查线束连接情况"
      else
        echo "J8 Link D 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  3.若有必要, 请替换其他OVX3J摄像头或者线束尝试恢复"
      fi
    else
      echo "J8 Link D 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi
fi

######################################     check OVX3J-J8 end   #########################################



echo "                          "
echo "--------------------------------------------------------------------------------"
echo "                          "

######################################        check J6 end      #########################################
result=$(i2ctransfer -f -y 0 w2@0x27 0x00 0x0D r1 2>&1)
if [ "$result" = "Error: i2c0 addr27 read failed" ]; then
  echo "J6 解串器异常,请联系硬件同事更换"
else
  #enable Link A remote channel
  i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xFE   #Link A Remote Channel enable

  link_reg=$(i2ctransfer -f -y 0 w2@0x27 0x00  0x1A  r1 2> /dev/null)   #Read Link A Lock status 
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2>&1)
    if [ "$result" != "Error: i2c0 addr40 read failed" ]; then
      echo "J6 Link A success"
    else
      echo "J6 Link A 连接异常"
      echo "  1.请仔细检查当前连接摄像头是否为IMX728"
      echo "  2.若当前连接摄像头为IMX728, 请替换其他IMX728摄像头或者检查线束连接情况"
    fi
  else
    #Set LINK-A GMSL rate 3G
    i2ctransfer -f -y 0 w3@0x27 0x00  0x10  0x21
    sleep 1
    #LINK-A reset one-shot
    i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x01
    sleep 1

    i2ctransfer -f -y 0 w3@0x42 0x00  0x00  0x86 2> /dev/null
    i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xFE 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x44  0x22 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x45  0x6c 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x42  0xa2 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x43  0x00 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x02  0x43 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x08  0x64 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x11  0x40 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x18  0x6c 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x83  0x00 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x05  0x70  0x0c 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0xf0  0x59 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0xf1  0x09 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x03  0x03 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x06  0xb0 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x02  0xd3  0x90 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x01  0x04 2> /dev/null

    sleep 1

    result=$(i2ctransfer -f -y 0 w2@0x36 0x9C 0x95 r1 2> /dev/null)
    if [ "$result" = "0x01" ]; then
      echo "J6 Link A 连接不匹配:"
      echo "  当前摄像头为环视,请替换为前视摄像头"
    elif [ "$result" = "0x00" ]; then
      echo "J6 Link A 连接不匹配:"
      echo "  当前摄像头为后视,请替换为前视摄像头"
    else
      link_vol=$(i2cget -f -y 0 0x70 0x0C)
      decimal_value3=$(( link_vol ))
      if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
        link_cur=$(i2cget -f -y 0 0x70 0x10)
        decimal_value0=$(printf "%d" "$link_cur")
        sleep 0.2
        link_cur=$(i2cget -f -y 0 0x70 0x10)
        decimal_value1=$(printf "%d" "$link_cur")
        sleep 0.2
        link_cur=$(i2cget -f -y 0 0x70 0x10)
        decimal_value2=$(printf "%d" "$link_cur")
        decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
        if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
          echo "J6 Link A 连接异常"
          echo "  1.请仔细检查当前连接摄像头是否为IMX728"
          echo "  2.若当前连接摄像头为IMX728, 请替换其他IMX728摄像头或者检查线束连接情况"
        else
          echo "J6 Link A 连接异常:"
          echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
          echo "  2.请仔细检查当前连接摄像头是否为IMX728"
          echo "  3.若有必要, 请替换其他IMX728摄像头或者线束尝试恢复"
        fi
      else
        echo "J6 Link A 电压偏小,请联系硬件同事检查摄像头供电情况"
      fi
    fi
  fi

  echo "                          "

  #enable Link B remote channel
  i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xFB   #Link B Remote Channel enable
  link_reg=$(i2ctransfer -f -y 0 w2@0x27 0x00  0x0A  r1 2> /dev/null)   #Read Link B Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2>&1)
    if [ "$result" != "Error: i2c0 addr40 read failed" ]; then
      echo "J6 Link B success"
    else
      echo "J6 Link B 连接异常"
      echo "  1.请仔细检查当前连接摄像头是否为IMX728"
      echo "  2.若当前连接摄像头为IMX728, 请替换其他IMX728摄像头或者检查线束连接情况"
    fi
  else
    #Set LINK-B GMSL rate 3G
    i2ctransfer -f -y 0 w3@0x27 0x00  0x10  0x12
    sleep 1
    ##LINK-B reset one-shot
    i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x02
    sleep 1

    i2ctransfer -f -y 0 w3@0x42 0x00  0x00  0x86 2> /dev/null
    i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xFB 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x44  0x22 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x45  0x6c 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x42  0xa2 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x43  0x00 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x02  0x43 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x08  0x64 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x11  0x40 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x18  0x6c 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0x83  0x00 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x05  0x70  0x0c 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0xf0  0x59 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x03  0xf1  0x09 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x03  0x03 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x06  0xb0 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x02  0xd3  0x90 2> /dev/null
    i2ctransfer -f -y 0 w3@0x43 0x00  0x01  0x04 2> /dev/null

    sleep 1

    result=$(i2ctransfer -f -y 0 w2@0x36 0x9C 0x95 r1 2> /dev/null)
    if [ "$result" = "0x01" ]; then
      echo "J6 Link B 连接不匹配:"
      echo "  当前摄像头为环视,请替换为前视摄像头"
    elif [ "$result" = "0x00" ]; then
      echo "J6 Link B 连接不匹配:"
      echo "  当前摄像头为后视,请替换为前视摄像头"
    else
      link_vol=$(i2cget -f -y 0 0x70 0x0C)
      decimal_value3=$(( link_vol ))
      if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
        link_cur=$(i2cget -f -y 0 0x70 0x11)
        decimal_value0=$(printf "%d" "$link_cur")
        sleep 0.2
        link_cur=$(i2cget -f -y 0 0x70 0x11)
        decimal_value1=$(printf "%d" "$link_cur")
        sleep 0.2
        link_cur=$(i2cget -f -y 0 0x70 0x11)
        decimal_value2=$(printf "%d" "$link_cur")
        decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
        if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
          echo "J6 Link B 连接异常"
          echo "  1.请仔细检查当前连接摄像头是否为IMX728"
          echo "  2.若当前连接摄像头为IMX728, 请替换其他IMX728摄像头或者检查线束连接情况"
        else
          echo "J6 Link B 连接异常:"
          echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
          echo "  2.请仔细检查当前连接摄像头是否为IMX728"
          echo "  3.若有必要, 请替换其他IMX728摄像头或者线束尝试恢复"
        fi
      else
        echo "J6 Link B 电压偏小,请联系硬件同事检查摄像头供电情况"
      fi
    fi
  fi

  echo "                          "
  #enable Link C remote channel
  i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xEF   #Link C Remote Channel enable
  i2ctransfer -f -y 0 w3@0x27 0x00  0x11  0x21
  sleep 1
  i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x04
  sleep 1

  link_reg=$(i2ctransfer -f -y 0 w2@0x27 0x00  0x0B  r1 2> /dev/null)   #Read Link C Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2>&1)
    if [ "$result" != "Error: i2c0 addr40 read failed" ]; then
      echo "J6 Link C 连接不匹配:"
      echo "  当前摄像头为IMX728,请替换为OVX3J"
    else
      #Sensor I2C0 Eable
      i2ctransfer -f -y 0 w3@0x27 0x00  0x11  0x21
      sleep 1
      i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x04
      sleep 1
      i2ctransfer -f -y 0 w3@0x42 0x00  0x00  0x86 2> /dev/null
      i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xEF 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x44  0x22 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x45  0x6c 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x42  0xa2 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x43  0x00 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x02  0x43 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x03  0x08  0x64 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x03  0x11  0x40 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x03  0x18  0x6c 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x03  0x83  0x00 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x05  0x70  0x0c 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x03  0xf0  0x59 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x03  0xf1  0x09 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x03  0x03 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x06  0xb0 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x02  0xd3  0x90 2> /dev/null
      i2ctransfer -f -y 0 w3@0x43 0x00  0x01  0x04 2> /dev/null

      sleep 1

      result=$(i2ctransfer -f -y 0 w2@0x36 0x9C 0x95 r1 2> /dev/null)
      if [ "$result" = "0x00" ]; then
        echo "J6 Link C success"
      else
        echo "J6 Link C 连接不匹配:"
        echo "  当前摄像头为环视,请替换为后视摄像头"
      fi
    fi
  else
    link_vol=$(i2cget -f -y 0 0x70 0x0F)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 0 0x70 0x13)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 0 0x70 0x13)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 0 0x70 0x13)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J6 Link C 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  2.若当前连接摄像头为OVX3J, 请替换其他OVX3J摄像头或者检查线束连接情况"
      else
        echo "J6 Link C 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OVX3J"
        echo "  3.若有必要, 请替换其他OVX3J摄像头或者线束尝试恢复"
      fi
    else
      echo "J6 Link C 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi
fi

echo "                          "
echo "--------------------------------------------------------------------------------"
echo "                          "


gpio_debug -g 461 0 0 > /dev/null 2>&1
gpio_debug -g 510 0 0 > /dev/null 2>&1
gpio_debug -g 503 0 0 > /dev/null 2>&1
gpio_debug -g 484 0 0 > /dev/null 2>&1

#POC Disable
#i2ctransfer -f -y 0 w3@0x70 0x00  0x01  0x00   # Des0 Sensor POC Disable
#i2ctransfer -f -y 1 w3@0x75 0x00  0x01  0x00   # Des1 Sensor POC Disable
#i2ctransfer -f -y 2 w3@0x76 0x00  0x01  0x00   # Des2 Sensor POC Disable