#include "../include/zjb.hpp"

// Armor::Armor(LightBar l,LightBar r):left(l),right(r)
// {
//     center = (l.center + r.center)/2;

//     Point2f pl[4];
//     Point2f pr[4];

//     l.rect.points(pl);
//     r.rect.points(pr);

//     pts.push_back(pl[1]);
//     pts.push_back(pl[2]);
//     pts.push_back(pr[0]);
//     pts.push_back(pr[3]);
   
// }

Armor::Armor(LightBar l, LightBar r):left(l), right(r)
{
    center = (l.center + r.center) * 0.5f;

    Point2f pl[4], pr[4];
    l.rect.points(pl);
    r.rect.points(pr);

    vector<Point2f> all;

    for(int i=0;i<4;i++) all.push_back(pl[i]);
    for(int i=0;i<4;i++) all.push_back(pr[i]);

    // ===== 按y排序（上→下）=====
    sort(all.begin(), all.end(),
        [](const Point2f& a,const Point2f& b)
        {
            return a.y < b.y;
        });

    vector<Point2f> top(all.begin(), all.begin()+4);
    vector<Point2f> bottom(all.begin()+4, all.end());

    // ===== 上边按x排序 =====
    sort(top.begin(), top.end(),
        [](const Point2f& a,const Point2f& b)
        {
            return a.x < b.x;
        });

    // ===== 下边按x排序 =====
    sort(bottom.begin(), bottom.end(),
        [](const Point2f& a,const Point2f& b)
        {
            return a.x < b.x;
        });

    pts.clear();

    // 左上
    pts.push_back(top[0]);

    // 右上
    pts.push_back(top.back());

    // 右下
    pts.push_back(bottom.back());

    // 左下
    pts.push_back(bottom[0]);
}

vector<Armor> matchArmor(const vector<LightBar> &lights)//
{
    struct MatchInfo {
        int idx1, idx2;
        float score;
    };
    vector<MatchInfo> allMatches;

    // 第一步：找出所有可能的灯条配对，并计算相似度得分
    for(int i = 0; i < lights.size(); i++)
    {
        for(int j = i + 1; j < lights.size(); j++)// 遍历所有灯条组合
        {
            auto l1 = lights[i];
            auto l2 = lights[j];// 两个灯条

            float angleDiff = abs(l1.angle - l2.angle);
            if (angleDiff > 60)// 灯条角度差异过大，可能不是同一装甲板的灯条
                continue;

            float lenDiff = abs(l1.length - l2.length) / max(l1.length, l2.length);
            if (lenDiff > 0.5)// 灯条长度差异过大，可能不是同一装甲板的灯条
                continue;

            float yDiff = abs(l1.center.y - l2.center.y);// 灯条的y坐标差异不应过大，否则可能不是同一装甲板的灯条
            if (yDiff > 1.2 * max(l1.length, l2.length))
                continue;

            float xDiff = abs(l1.center.x - l2.center.x);
            float ratio = xDiff / max(l1.length, l2.length);

            if (ratio < 1.5 || ratio > 4)// 装甲板的宽高比大约在2.0到2.3之间
                continue;

            // 计算得分：角度差异越小、长度差异越小、y差异越小、宽度比越接近最佳值，得分越高
            float score = 1.0f / (angleDiff * 0.1f + lenDiff * 0.5f +
                                  yDiff / max(l1.length, l2.length) * 0.3f +
                                  abs(ratio - 1.5f) * 0.2f + 0.001f);

            MatchInfo match;
            match.idx1 = i;
            match.idx2 = j;
            match.score = score;
            allMatches.push_back(match);
        }
    }

    // 第二步：按得分从高到低排序
    sort(allMatches.begin(), allMatches.end(),
         [](const MatchInfo &a, const MatchInfo &b) {
             return a.score > b.score;
         });

    // 第三步：贪心选择不冲突的匹配
    vector<bool> used(lights.size(), false);
    vector<Armor> armors;

    for (auto &m : allMatches)
    {
        if (!used[m.idx1] && !used[m.idx2])
        {
            // 确保灯条有合理的左右位置关系
            if (lights[m.idx1].center.x > lights[m.idx2].center.x)
                armors.emplace_back(lights[m.idx2], lights[m.idx1]);
            else
                armors.emplace_back(lights[m.idx1], lights[m.idx2]);

            used[m.idx1] = true;
            used[m.idx2] = true;
        }
    }
    return armors;
}