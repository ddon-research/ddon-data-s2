struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o0_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[30];
    r0_.x = _e4.xxxx.x;
    let _e10 = r0_;
    let _e14 = c[22];
    r0_.x = (_e10.xxxx + _e14.zzzz).x;
    let _e22 = c[28];
    r1_.x = _e22.x;
    r1_.y = _e22.y;
    r1_.z = _e22.z;
    let _e31 = v0_;
    let _e34 = r1_;
    let _e38 = c[29];
    let _e41 = ((_e31.xxyz * _e34.xxyz) + _e38.xxyz);
    r0_.y = _e41.y;
    r0_.z = _e41.z;
    r0_.w = _e41.w;
    let _e51 = c[2];
    let _e54 = r0_;
    let _e58 = r0_;
    let _e61 = ((_e51.yzww * -(_e54.xxxx)) + _e58.yzww);
    r1_.x = _e61.x;
    r1_.y = _e61.y;
    r1_.z = _e61.z;
    let _e70 = r1_;
    let _e74 = c[5];
    r2_ = (_e70.yyyy * _e74);
    let _e78 = r1_;
    let _e82 = c[4];
    let _e84 = r2_;
    r2_ = ((_e78.xxxx * _e82) + _e84);
    let _e89 = r1_;
    let _e93 = c[6];
    let _e95 = r2_;
    r1_ = ((_e89.zzzz * _e93) + _e95);
    let _e100 = r1_;
    let _e103 = c[7];
    o1_ = (_e100 + _e103);
    let _e107 = r0_;
    let _e111 = c[24];
    r1_ = (_e107.zzzz * _e111);
    let _e115 = r0_;
    let _e119 = c[23];
    let _e121 = r1_;
    r1_ = ((_e115.yyyy * _e119) + _e121);
    let _e126 = r0_;
    let _e130 = c[25];
    let _e132 = r1_;
    r0_ = ((_e126.wwww * _e130) + _e132);
    let _e137 = r0_;
    let _e140 = c[26];
    r0_ = (_e137 + _e140);
    let _e144 = r0_;
    r1_.x = vec4((1f / _e144.wwww.w)).x;
    let _e154 = r0_;
    let _e156 = r1_;
    r0_ = (_e154 * _e156.xxxx);
    let _e161 = r0_;
    let _e164 = c[31];
    let _e165 = (_e161 * _e164);
    r0_.x = _e165.x;
    r0_.y = _e165.y;
    let _e172 = r0_;
    o0_.z = _e172.z;
    o0_.w = _e172.w;
    let _e179 = r0_;
    let _e181 = fract(_e179.xyxy);
    r0_.z = _e181.z;
    r0_.w = _e181.w;
    let _e188 = r0_;
    let _e192 = r0_;
    let _e193 = (-(_e188.zwzw) + _e192);
    r0_.x = _e193.x;
    r0_.y = _e193.y;
    let _e201 = c[31];
    r0_.z = _e201.z;
    r0_.w = _e201.w;
    let _e208 = r0_;
    let _e211 = r0_;
    let _e215 = c[27];
    o0_.x = ((_e208.xxxx * _e211.zzzz) + -(_e215.xxxx)).x;
    let _e224 = r0_;
    let _e227 = r0_;
    let _e231 = c[27];
    o0_.y = ((_e224.yyyy * _e227.wwww) + _e231.yyyy).y;
    let _e239 = o0_;
    let _e241 = o1_;
    return Output(_e239, _e241);
}
