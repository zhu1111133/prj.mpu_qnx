Error_Message=i2ctransfer: I2C_RDWR: Remote I/O error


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

echo "                          "
echo "--------------------------------------------------------------------------------"
echo "                          "

######################################     check OX03C10-J6      #########################################
#serial_addr = 0x42, // serial i2c addr
#sensor_addr = 0x36, // sensor i2c addr
#eeprom_addr = 0x50, // eeprom i2c addr

result=$(i2ctransfer -f -y 1 w2@0x27 0x00 0x0D r1 2> /dev/null)
if [ "$result" = "$Error_Message" ]; then
  echo "J6 解串器异常,请联系硬件同事更换"
else

  #enable Link A remote channel
  i2ctransfer -f -y 1 w3@0x27 0x00  0x03  0xFE   #Link A Remote Channel enable

  link_reg=$(i2ctransfer -f -y 1 w2@0x27 0x00  0x1A  r1 2> /dev/null)   #Read Link A Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 1 w2@0x42 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J6 Link A 连接不匹配:"
      echo "  当前摄像头为ISX031,请替换为OX03C10"
    else
      echo "J6 Link A success"
    fi
  else
    link_vol=$(i2cget -f -y 1 0x75 0x0C)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 1 0x75 0x10)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x10)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x10)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J6 Link A 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  2.若当前连接摄像头为OX03C10, 请替换其他OX03C10摄像头或者检查线束连接情况"
      else
        echo "J6 Link A 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  3.若有必要, 请替换其他OX03C10摄像头或者线束尝试恢复"
      fi
    else
      echo "J6 Link A 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link B remote channel
  i2ctransfer -f -y 1 w3@0x27 0x00  0x03  0xFB   #Link B Remote Channel enable

  link_reg=$(i2ctransfer -f -y 1 w2@0x27 0x00  0x0A  r1 2> /dev/null)   #Read Link B Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 1 w2@0x42 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J6 Link B 连接不匹配:"
      echo "  当前摄像头为ISX031,请替换为OX03C10"
    else
      echo "J6 Link B success"
    fi
  else
    link_vol=$(i2cget -f -y 1 0x75 0x0D)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 1 0x75 0x11)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x11)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x11)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J6 Link B 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  2.若当前连接摄像头为OX03C10, 请替换其他OX03C10摄像头或者检查线束连接情况"
      else
        echo "J6 Link B 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  3.若有必要, 请替换其他OX03C10摄像头或者线束尝试恢复"
      fi
    else
      echo "J6 Link B 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link C remote channel
  i2ctransfer -f -y 1 w3@0x27 0x00  0x03  0xEF   #Link C Remote Channel enable

  link_reg=$(i2ctransfer -f -y 1 w2@0x27 0x00  0x0B  r1 2> /dev/null)   #Read Link C Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 1 w2@0x42 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J6 Link C 连接不匹配:"
      echo "  当前摄像头为ISX031,请替换为OX03C10"
    else
      echo "J6 Link C success"
    fi
  else
    link_vol=$(i2cget -f -y 1 0x75 0x0F)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 1 0x75 0x13)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x13)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x13)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J6 Link C 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  2.若当前连接摄像头为OX03C10, 请替换其他OX03C10摄像头或者检查线束连接情况"
      else
        echo "J6 Link C 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  3.若有必要, 请替换其他OX03C10摄像头或者线束尝试恢复"
      fi
    else
      echo "J6 Link C 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link D remote channel
  i2ctransfer -f -y 1 w3@0x27 0x00  0x03  0xBF   #Link D Remote Channel enable

  link_reg=$(i2ctransfer -f -y 1 w2@0x27 0x00  0x0C  r1 2> /dev/null)   #Read Link C Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 1 w2@0x42 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J6 Link D 连接不匹配:"
      echo "  当前摄像头为ISX031,请替换为OX03C10"
    else
      echo "J6 Link D success"
    fi
  else
    link_vol=$(i2cget -f -y 1 0x75 0x0E)
    decimal_value3=$(( link_vol ))
    if [ "$(echo "$decimal_value3 >= 130" | bc)" -eq 1 ]; then
      link_cur=$(i2cget -f -y 1 0x75 0x12)
      decimal_value0=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x12)
      decimal_value1=$(printf "%d" "$link_cur")
      sleep 0.2
      link_cur=$(i2cget -f -y 1 0x75 0x12)
      decimal_value2=$(printf "%d" "$link_cur")
      decimal_value=$(echo "scale=6; ($decimal_value0 + $decimal_value1 + $decimal_value2) / 3" | bc)
      if [ `echo "$decimal_value >= 5.0" |bc` -eq 1 ];then
        echo "J6 Link D 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  2.若当前连接摄像头为OX03C10, 请替换其他OX03C10摄像头或者检查线束连接情况"
      else
        echo "J6 Link D 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为OX03C10"
        echo "  3.若有必要, 请替换其他OX03C10摄像头或者线束尝试恢复"
      fi
    else
      echo "J6 Link D 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi
fi
######################################     check OX03C10-J6 end   #########################################

echo "                          "
echo "--------------------------------------------------------------------------------"
echo "                          "

######################################     check ISX031-J4 end   #########################################
result=$(i2ctransfer -f -y 2 w2@0x27 0x00 0x0D r1 2> /dev/null)
if [ "$result" = "$Error_Message" ]; then
  echo "J4 解串器异常,请联系硬件同事更换"
else
  i2ctransfer -f -y 2 w3@0x27 0x00  0x03  0xFE   #Link A Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x27 0x00  0x1A  r1 2> /dev/null)   #Read Link A Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J4 Link A 连接不匹配:"
      echo "  当前摄像头为OX03C10,请替换为ISX031"
    else
      echo "J4 Link A success"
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
        echo "J4 Link A 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为ISX031"
        echo "  2.若当前连接摄像头为ISX031, 请替换其他ISX031摄像头或者检查线束连接情况"
      else
        echo "J4 Link A 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为ISX031"
        echo "  3.若有必要, 请替换其他ISX031摄像头或者线束尝试恢复"
      fi
    else
      echo "J4 Link A 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link B remote channel
  i2ctransfer -f -y 2 w3@0x27 0x00  0x03  0xFB   #Link B Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x27 0x00  0x0A  r1 2> /dev/null)   #Read Link B Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J4 Link B 连接不匹配:"
      echo "  当前摄像头为OX03C10,请替换为ISX031"
    else
      echo "J4 Link B success"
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
        echo "J4 Link B 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为ISX031"
        echo "  2.若当前连接摄像头为ISX031, 请替换其他ISX031摄像头或者检查线束连接情况"
      else
        echo "J4 Link B 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为ISX031"
        echo "  3.若有必要, 请替换其他ISX031摄像头或者线束尝试恢复"
      fi
    else
      echo "J4 Link B 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link C remote channel
  i2ctransfer -f -y 2 w3@0x27 0x00  0x03  0xEF   #Link C Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x27 0x00  0x0B  r1 2> /dev/null)   #Read Link C Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J4 Link C 连接不匹配:"
      echo "  当前摄像头为OX03C10,请替换为ISX031"
    else
      echo "J4 Link C success"
    fi
  else
    link_vol=$(i2cget -f -y 2 0x76 0x0F)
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
        echo "J4 Link C 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为ISX031"
        echo "  2.若当前连接摄像头为ISX031, 请替换其他ISX031摄像头或者检查线束连接情况"
      else
        echo "J4 Link C 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为ISX031"
        echo "  3.若有必要, 请替换其他ISX031摄像头或者线束尝试恢复"
      fi
    else
      echo "J4 Link C 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi

  echo "                          "

  #enable Link D remote channel
  i2ctransfer -f -y 2 w3@0x27 0x00  0x03  0xBF   #Link D Remote Channel enable

  link_reg=$(i2ctransfer -f -y 2 w2@0x27 0x00  0x0C  r1 2> /dev/null)   #Read Link D Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 2 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" = "$Error_Message" ]; then
      echo "J4 Link D 连接不匹配:"
      echo "  当前摄像头为OX03C10,请替换为ISX031"
    else
      echo "J4 Link D success"
    fi
  else
    link_vol=$(i2cget -f -y 2 0x76 0x0D)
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
        echo "J4 Link D 连接异常"
        echo "  1.请仔细检查当前连接摄像头是否为ISX031"
        echo "  2.若当前连接摄像头为ISX031, 请替换其他ISX031摄像头或者检查线束连接情况"
      else
        echo "J4 Link D 连接异常:"
        echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
        echo "  2.请仔细检查当前连接摄像头是否为ISX031"
        echo "  3.若有必要, 请替换其他ISX031摄像头或者线束尝试恢复"
      fi
    else
      echo "J4 Link D 电压偏小,请联系硬件同事检查摄像头供电情况"
    fi
  fi
fi

######################################     check ISX031-J4 end   #########################################

echo "                          "
echo "--------------------------------------------------------------------------------"
echo "                          "

######################################        check J5 end      #########################################
result=$(i2ctransfer -f -y 0 w2@0x27 0x00 0x0D r1 2> /dev/null)
if [ "$result" = "$Error_Message" ]; then
  echo "J5 解串器异常,请联系硬件同事更换"
else
  #enable Link A remote channel
  i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xFE   #Link A Remote Channel enable

  link_reg=$(i2ctransfer -f -y 0 w2@0x27 0x00  0x1A  r1 2> /dev/null)   #Read Link A Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" != "$Error_Message" ]; then
      echo "J5 Link A success"
    fi
  else
    #Set LINK-A GMSL rate 3G
    i2ctransfer -f -y 0 w3@0x27 0x00  0x10  0x21
    sleep 1
    #LINK-A reset one-shot
    i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x01
    sleep 1

    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" != "$Error_Message" ]; then
      echo "J5 Link A 连接不匹配:"
      echo "  当前摄像头为ISX031,请替换为OX08B40"
    else
      result=$(i2ctransfer -f -y 0 w2@0x42 0x00 0x0D r1 2> /dev/null)
      if [ "$result" != "$Error_Message" ]; then
          echo "J5 Link A 连接不匹配:"
          echo "  当前摄像头为OX03C10,请替换为OX08B40"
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
            echo "J5 Link A 连接异常"
            echo "  1.请仔细检查当前连接摄像头是否为OX08B40"
            echo "  2.若当前连接摄像头为OX08B40, 请替换其他OX08B40摄像头或者检查线束连接情况"
          else
            echo "J5 Link A 连接异常:"
            echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
            echo "  2.请仔细检查当前连接摄像头是否为OX08B40"
            echo "  3.若有必要, 请替换其他OX08B40摄像头或者线束尝试恢复"
          fi
        else
          echo "J5 Link A 电压偏小,请联系硬件同事检查摄像头供电情况"
        fi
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
    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" != "$Error_Message" ]; then
      echo "J5 Link B success"
    fi
  else
    #Set LINK-B GMSL rate 3G
    i2ctransfer -f -y 0 w3@0x27 0x00  0x10  0x12
    sleep 1
    #LINK-B reset one-shot
    i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x02
    sleep 1

    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" != "$Error_Message" ]; then
      echo "J5 Link B 连接不匹配:"
      echo "  当前摄像头为ISX031,请替换为OX08B40"
    else
      result=$(i2ctransfer -f -y 0 w2@0x42 0x00 0x0D r1 2> /dev/null)
      if [ "$result" != "$Error_Message" ]; then
          echo "J5 Link B 连接不匹配:"
          echo "  当前摄像头为OX03C10,请替换为OX08B40"
      else
        link_vol=$(i2cget -f -y 0 0x70 0x0D)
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
            echo "J5 Link B 连接异常"
            echo "  1.请仔细检查当前连接摄像头是否为OX08B40"
            echo "  2.若当前连接摄像头为OX08B40, 请替换其他OX08B40摄像头或者检查线束连接情况"
          else
            echo "J5 Link B 连接异常:"
            echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
            echo "  2.请仔细检查当前连接摄像头是否为OX08B40"
            echo "  3.若有必要, 请替换其他OX08B40摄像头或者线束尝试恢复"
          fi
        else
          echo "J5 Link A 电压偏小,请联系硬件同事检查摄像头供电情况"
        fi
      fi
    fi
  fi

  echo "                          "

  #enable Link C remote channel
  i2ctransfer -f -y 0 w3@0x27 0x00  0x03  0xEF   #Link C Remote Channel enable
  link_reg=$(i2ctransfer -f -y 0 w2@0x27 0x00  0x0B  r1 2> /dev/null)   #Read Link C Lock status
  temp=$(printf "%d" "$link_reg")
  lock_status=$(( temp & 0x08 ))

  if [ $lock_status -eq 8 ]; then
    result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2> /dev/null)
    if [ "$result" != "$Error_Message" ]; then
      echo "J5 Link C 连接不匹配:"
      echo "  当前摄像头为OX08B40,请替换为OX03C10"
    fi
  else
    #Set LINK-C GMSL rate 3G
    i2ctransfer -f -y 0 w3@0x27 0x00  0x11  0x21
    sleep 1
    #LINK-C reset one-shot
    i2ctransfer -f -y 0 w3@0x27 0x00  0x18  0x04
    sleep 1

    result=$(i2ctransfer -f -y 0 w2@0x42 0x00 0x0D r1 2> /dev/null)
    if [ "$result" != "$Error_Message" ]; then
      echo "J5 Link C success"
    else
      result=$(i2ctransfer -f -y 0 w2@0x40 0x00 0x0D r1 2> /dev/null)
      if [ "$result" != "$Error_Message" ]; then
        echo "J5 Link C 连接不匹配:"
        echo "  当前摄像头为ISX031,请替换为OX08B40"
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
            echo "J5 Link C 连接异常"
            echo "  1.请仔细检查当前连接摄像头是否为OX03C10"
            echo "  2.若当前连接摄像头为OX03C10, 请替换其他OX03C10摄像头或者检查线束连接情况"
          else
            echo "J5 Link C 连接异常:"
            echo "  1.电流偏小,请仔细检查摄像头和线束是否已经连接"
            echo "  2.请仔细检查当前连接摄像头是否为OX03C10"
            echo "  3.若有必要, 请替换其他OX03C10摄像头或者线束尝试恢复"
          fi
        else
          echo "J5 Link C 电压偏小,请联系硬件同事检查摄像头供电情况"
        fi
      fi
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