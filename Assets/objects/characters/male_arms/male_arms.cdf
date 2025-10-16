<CharacterDefinition CryXmlVersion="2">
	<Model File="objects/characters/male_arms/male_arms.chr" Material="objects/characters/male_arms/male_arms.mtl"/>
	<AttachmentList>
		<Attachment Type="CA_SKIN" AName="skin" Binding="objects/characters/male_arms/male_arms.skin" Material="objects/characters/male_arms/male_arms.mtl" Flags="0"/>
		<Attachment Type="CA_BONE" AName="pistol_attachment" RelRotation="1,0,0,0" RelPosition="0,0,0" BoneName="pistol_attachment" Flags="0"/>
		<Attachment Type="CA_BONE" AName="western_shotgun_attachment" RelRotation="1,0,0,0" RelPosition="0,0,0" BoneName="western_shotgun_attachment" Flags="0"/>
		<Attachment Type="CA_BONE" AName="rifle_m4_attachment" RelRotation="1,0,0,0" RelPosition="0,0,0" BoneName="rifle_m4_attachment" Flags="0"/>
		<Attachment Type="CA_BONE" AName="double_barrel_shotgun_attachment" RelRotation="1,0,0,0" RelPosition="0,0,0" BoneName="double_barrel_shotgun_attachment" Flags="0"/>
	</AttachmentList>
	<Modifiers>
		<element enabled="true">
			<instance type="ConstraintPoint">
				<data draw="false" weight="1">
					<drivenNode name="root"/>
					<point>
						<node name="root"/>
						<localOffset x="0" y="0" z="0"/>
						<worldOffset x="0" y="-0.089999998" z="0"/>
					</point>
					<weightNode name=""/>
				</data>
			</instance>
		</element>
	</Modifiers>
</CharacterDefinition>