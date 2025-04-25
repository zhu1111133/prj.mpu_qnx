<script setup>

import axios from "axios"
import { message } from 'ant-design-vue';

defineProps({
    msg: {
        type: String,
        required: true
    }
})

function startRecovery() {
    var host = window.location.host
    console.log(host)
    // post请求方式
    axios.post("http://" + host + "/ecuupgrade",
        {
          "config":"/ota/update.zip",
          "rsa":"/ota/update.rsa"
        }
        )
        .catch(error => {
            // 处理错误情况
          message.error('无法连接');
        })
        .then(res => {
            console.log(res.data);
        })
}

</script>

<template>
    <div class="greetings">
        <h1 class="red">{{ msg }}</h1>
        <h3>
            <a-button size="large" type="primary" @click=startRecovery>开始恢复</a-button>
        </h3>
    </div>
</template>

<style scoped>
h1 {
    font-weight: 500;
    font-size: 2.6rem;
    position: relative;
    top: -10px;
}

h3 {
    font-size: 1.2rem;
}

.greetings h1,
.greetings h3 {
    text-align: center;
}

@media (min-width: 1024px) {

    .greetings h1,
    .greetings h3 {
        text-align: left;
    }
}
</style>
