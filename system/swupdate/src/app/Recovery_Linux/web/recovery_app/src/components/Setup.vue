<script>

import axios from "axios"
import { notification } from 'ant-design-vue';

export default {
    data() {
        return {
            timer: "",
            current: 0,
            percent: 100,
            status: "process",
            msg:"",
            description:"",
            color: "red",
            items: [
                {
                    title: 'Connecting',
                    description: '连接中'

                },
                {
                    title: 'Waiting',
                    description: '设备连接成功，请在升级包都准备好后，点击[开始恢复]'

                },
                {
                    title: 'Verify & Decompress',
                    description: '校验解压中'

                },
                {
                    title: 'Installing',
                    description: '正在安装中',

                },
                {
                    title: 'Finish',
                    description: '安装完成',
                },
                {
                    title: 'Restarting..',
                    description: '重启中',
                },
            ]
        };
    },
    methods: {

        start() {
            this.timer = setInterval(this.valueChange, 5000); // 注意: 第一个参数为方法名的时候不要加括号;
        },

        openNotification(msg, desciption) {
            notification['error']({
                message: msg,
                description:desciption

            })

        },

        openSuccessNotify() {
            notification['success']({
                     message: 'Success',
                    description:'升级成功，系统将会自动重启',
                style: {
                    width: '800px',
                    marginLeft: `${335 - 600}px`,
                    backgroundColor: 'green',
                },
        })
        },

        openFailedNotify() {
            notification['error']({
                     message: 'Failed',
                    description:'升级失败',
                style: {
                    width: '800px',
                    marginLeft: `${335 - 600}px`,
                    backgroundColor: 'red',
                },
        })
        },

        valueChange() {
            // get请求方式
            var host = window.location.host
            axios.get("http://" + host + "/ecuupgraderesult")
                .catch(error => {
                    this.status = "error"
                    this.current = 0
                    this.openNotification('连接断开','请检测连接...')

                })
                .then(res => {
                    this.current = res.data.current
                    this.percent = res.data.percent
                    this.status = res.data.status
                    if (this.current == 0)
                    {
                      this.msg = res.data.msg
                      this.description = res.data.description
                      this.openNotification(this.msg, res.data.description)
                    }

                    if (this.current == 5)
                    {
                        this.openSuccessNotify()
                    }

                    if (this.status == "error")
                    {
                        this.openFailedNotify()
                    }
                    console.log(res.data)
                })
        },


        over() {
            clearInterval(this.timer);
        }

    },
    mounted() {
        this.start()
    },
    beforeDestroy() {
        clearInterval(this.timer);
    },
};



</script>

<template>
    <div>
        
        <a-steps direction="vertical" size="large" :current="current" :status="status" :percent="percent"
            label-placement="vertical" :items="items" />


    </div>
</template>


