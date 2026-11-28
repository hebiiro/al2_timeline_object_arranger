#pragma once

namespace apn::arranger
{
	//
	// このクラスはタイムラインアイテムを上から順番にずらします。
	//
	struct shift_down_t : action_t
	{
		//
		// アクションを実行します。
		//
		virtual void execute() override
		{
			MY_TRACE_FUNC("");

			// ずらす量(時間)を取得します。
			auto shift_sec = hive.elements[hive.c_index.c_shift].sec;
			MY_TRACE_REAL(shift_sec);

			// 基準レイヤーを取得します。
			auto base_layer = bound.top_layer;
			MY_TRACE_INT(base_layer);

			// 選択ノードを走査します。
			for (auto& node : selection)
			{
				// 増幅量です。
				auto amplitude = node->before.layer_set - base_layer;
				if (amplitude <= 0) continue;
				MY_TRACE_INT(amplitude);

				// 位置をずらします。
				node->after.sec_start = node->before.sec_start + shift_sec * amplitude;
				node->after.sec_end = node->before.sec_end + shift_sec * amplitude;
			}

			return __super::execute();
		}
	};
}
