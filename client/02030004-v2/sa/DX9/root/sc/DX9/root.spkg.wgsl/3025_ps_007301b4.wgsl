struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e21 = vPos;
    let _e22 = (vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx + _e21);
    r0_.x = _e22.x;
    r0_.y = _e22.y;
    let _e29 = r0_;
    let _e32 = c[6];
    let _e34 = (_e29 * _e32.zwzw);
    r0_.x = _e34.x;
    r0_.y = _e34.y;
    let _e41 = r0_;
    let _e46 = textureSample(t0_, s0_, _e41.xy);
    r0_ = _e46;
    let _e49 = r0_;
    r0_.x = vec4(dot(_e49.xyz, vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yzww.xyz)).x;
    let _e64 = r0_;
    let _e68 = c[3];
    r0_.x = (_e64.xxxx + _e68.zzzz).x;
    let _e75 = r0_;
    r0_.x = vec4((1f / _e75.xxxx.w)).x;
    let _e86 = c[4];
    let _e89 = r0_;
    let _e92 = v2_;
    r0_.x = ((_e86.zzzz * _e89.xxxx) + -(_e92.zzzz)).x;
    let _e101 = r0_;
    let _e105 = v1_;
    let _e115 = ((abs(_e101.xxxx) * _e105.wwww) + -(vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).yxzw));
    r0_.x = _e115.x;
    r0_.y = _e115.y;
    let _e122 = r0_;
    let _e131 = r0_;
    r0_.x = select(abs(_e131.yyyy), vec4<f32>(0.5f, 1f, 0.003921569f, 0.0000153787f).xxxx, (_e122.xxxx >= vec4(0f))).x;
    let _e142 = r0_;
    r0_.x = ((_e142.xxxx * -(vec4<f32>(2f, 1f, -1f, -0f).xxxx)) + vec4<f32>(2f, 1f, -1f, -0f).yyyy).x;
    let _e163 = r0_;
    let _e166 = v0_;
    r0_.y = (_e163.xxxx * _e166.wwww).y;
    let _e173 = v0_;
    let _e176 = r0_;
    let _e181 = c[7];
    r0_.x = ((_e173.wwww * -(_e176.xxxx)) + _e181.xxxx).x;
    let _e189 = r0_;
    r1_ = select(vec4<f32>(2f, 1f, -1f, -0f).wwww, vec4<f32>(2f, 1f, -1f, -0f).zzzz, (_e189.xxxx >= vec4(0f)));
    let _e209 = r1_;
    if ((((_e209.x < 0f) || (_e209.y < 0f)) || (_e209.z < 0f)) || (_e209.w < 0f)) {
        discard;
    }
    let _e224 = c[5];
    let _e227 = v0_;
    let _e229 = (_e224.xxxx * _e227.xyyz);
    r0_.x = _e229.x;
    r0_.z = _e229.z;
    r0_.w = _e229.w;
    let _e238 = r0_;
    r0_.x = vec4(inverseSqrt(abs(_e238.xxxx.w))).x;
    let _e248 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e248.zzzz.w))).z;
    let _e258 = r0_;
    r0_.w = vec4(inverseSqrt(abs(_e258.wwww.w))).w;
    let _e268 = r0_;
    oC0_.x = vec4((1f / _e268.xxxx.w)).x;
    let _e278 = r0_;
    oC0_.y = vec4((1f / _e278.zzzz.w)).y;
    let _e288 = r0_;
    oC0_.z = vec4((1f / _e288.wwww.w)).z;
    let _e298 = r0_;
    oC0_.w = _e298.yyyy.w;
    let _e304 = oC0_;
    return Output(_e304);
}
