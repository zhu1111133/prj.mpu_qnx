#version 320 es
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec2 a_texCoord;
out vec3 v_texCoord;

void main()
{
	vec3 tmp_position = a_position;

	v_texCoord.xy = a_texCoord;
	v_texCoord.z = float(gl_InstanceID);

	if (v_texCoord.z < 0.5) {
		tmp_position.y = tmp_position.y - 1.5;
	} else if (v_texCoord.z < 1.5) {
		tmp_position.y = tmp_position.y - 1.5;
		tmp_position.x = tmp_position.x + 0.5;
	} else if (v_texCoord.z < 2.5) {
		tmp_position.y = tmp_position.y - 1.0;
	} else if (v_texCoord.z < 3.5) {
		tmp_position.y = tmp_position.y - 1.0;
		tmp_position.x = tmp_position.x + 0.5;
	} else if (v_texCoord.z < 4.5) {
		tmp_position.y = tmp_position.y - 0.5;
	} else if (v_texCoord.z < 5.5) {
		tmp_position.x = tmp_position.x + 0.5;
		tmp_position.y = tmp_position.y - 0.5;
	} else if (v_texCoord.z < 6.5) {
		;
	} else if (v_texCoord.z < 7.5) {
		tmp_position.x = tmp_position.x + 0.5;
	} else if (v_texCoord.z < 8.5) {
		tmp_position.x = tmp_position.x + 1.0;
		tmp_position.y = tmp_position.y - 1.5;
	} else if (v_texCoord.z < 9.5) {
		tmp_position.x = tmp_position.x + 1.5;
		tmp_position.y = tmp_position.y - 1.5;
	} else if (v_texCoord.z < 10.5) {
		tmp_position.x = tmp_position.x + 1.0;
		tmp_position.y = tmp_position.y - 1.0;
	}

	gl_Position = vec4(tmp_position, 1.0f);
}