<AnimDB FragDef="animations/mannequin/adb/male_arms_fragmentIds.xml" TagDef="animations/mannequin/adb/male_arms_tags.xml">
	<FragmentList>
		<idle>
			<Fragment BlendOutDuration="0.2" Tags="DoubleBarrelShotgun">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0"/>
					<Animation name="double_barrel_shotgun_idle" flags="Loop"/>
				</AnimLayer>
			</Fragment>
		</idle>
		<shoot>
			<Fragment BlendOutDuration="0.2" Tags="DoubleBarrelShotgun">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0"/>
					<Animation name="double_barrel_shotgun_fire" speed="1.15"/>
				</AnimLayer>
			</Fragment>
		</shoot>
	</FragmentList>
</AnimDB>